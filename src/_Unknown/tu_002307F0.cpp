#include "common.h"
#include "_Unknown/tu_002307F0.h"
#include "_Unknown/tu_0016B9A0.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "main/gamedata.h"
#include "main/lessonman.h"
#include "memfill.h"
#include "main/loadmodules.h"
#include "realmem.h"
#include "sound/fileparser.h"
#include "stdio.h"
#include "ui/resultsoverlay.h"
#include "string.h"

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// Descriptive name: Plays the narrator's line for the result of a race or showoff and returns whether it did.
int SayEventResult(cBXAudio* audio);
// Descriptive name: Plays the narrator's line for the player's race result once.
int SayRaceResult(cBXAudio* audio);
// Descriptive name: Plays the narrator's line for a single player's showoff medal once.
int SayShowoffResult(cBXAudio* audio);
// Descriptive name: Rates a player's result against the track's limits, as speech bits.
int GetResultBits(cBXAudio* audio, int id);
// Descriptive name: Returns the speech bit of the rider's character as the speaker.
int GetRiderSpeakerBit(cBoarder* rider);
// Descriptive name: Returns the speech bit of the rider's character as the one spoken to.
int GetRiderSubjectBit(cBoarder* rider);
int func_00234C38(cBXAudio* audio, cBoarder* rider, cBoarder* opponent);
#endif

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A25C0);

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A25D0);

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A25F0);

INCLUDE_ASM("_Unknown/tu_002307F0", GetSpeakerBit__Fi);
#ifdef SKIP_ASM
// Descriptive name: Returns the speech bit of a character.
int GetSpeakerBit(int value)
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

INCLUDE_ASM("_Unknown/tu_002307F0", GetTrackBit__Fv);
#ifdef SKIP_ASM
// The current track as a speech parameter.
// Descriptive name: Returns the narrator's speech bit for the current track.
int GetTrackBit()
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

INCLUDE_ASM("_Unknown/tu_002307F0", StoreNarratorHandle__Fi);
#ifdef SKIP_ASM
// Remembers the handle of the sentence that was queued.
// Descriptive name: Keeps the sample handle of the narrator line that was requested last.
void StoreNarratorHandle(int handle)
{
    gpBXAudio->Unknown7DC8 = handle;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", GetSpeechLanguageMask__FP8cBXAudio);
#ifdef SKIP_ASM
// The language as a speech parameter.
// Descriptive name: Returns the speech bit of the game's language.
int GetSpeechLanguageMask(cBXAudio* audio)
{
    switch (cAppMan::TheAppMan->Unknown58) {
    case kLanguageAmerican:
    case kLanguageBritish:
        return 1;
    case kLanguageJapanese:
        return 4;
    case kLanguageGerman:
        return 2;
    case kLanguageFrench:
        return 8;
    default:
        return 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", LoadNarratorBreakpoints__8cBXAudioPCc);
#ifdef SKIP_ASM
// Reads the narrator's lines from its script: the section `name`, then the one of the language.
void cBXAudio::LoadNarratorBreakpoints(const char* name)
{
    Unknown7DBC = new ("NarrSpeechBreakpoints", 0) cCircBuffer(10);
    Unknown7DC0 = new ("NarrSpeechSamples", 0) tAudioUnknown7C[15];
    Unknown7DC4 = 0;
    MEM_clear(Unknown7DC0, 15 * sizeof(tAudioUnknown7C));
    FileParser parser(kpNarratorScriptFilename, 0x10);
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
            sprintf(localName, "%s%s", name, suffixes[cAppMan::TheAppMan->Unknown58]);
            section = localName;
            break;
        }
        if (parser.FindSection(section)) {
            while (!parser.IsEOF()) {
                tAudioUnknown7C* line = &Unknown7DC0[Unknown7DC4++];
                int count = 0;
                char* id = parser.GetName();
                sscanf(id, "%d", &line->Unknown00);
                char value[0x400];
                parser.AssignString(id, value);
                int length = func_002FD260(value) + 1;
                char token[0x40];
                int used = 0;
                for (int i = 0; i < length; i++) {
                    if (value[i] == ' ' || value[i] == '\t') {
                        continue;
                    }
                    if (value[i] == ',' || value[i] == 0) {
                        if (used == 1 && (token[0] == 'b' || token[0] == 'B')) {
                            line->Unknown04[count] = -1;
                        } else {
                            token[used] = 0;
                            sscanf(token, "%d", &line->Unknown04[count]);
                        }
                        count++;
                        used = 0;
                    } else {
                        token[used++] = value[i];
                    }
                }
                line->Unknown04[count] = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", FreeNarratorBreakpoints__FP8cBXAudio);
#ifdef SKIP_ASM
// Descriptive name: Frees the breakpoints of the narrator's sentences.
void FreeNarratorBreakpoints(cBXAudio* audio)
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

INCLUDE_ASM("_Unknown/tu_002307F0", AddNarratorLine__FP8cBXAudioi);
#ifdef SKIP_ASM
// Speaks a numbered sentence: each thousand is another kind.
// Descriptive name: Sends the narrator event for a line number and requests its speech.
void AddNarratorLine(cBXAudio* audio, int line)
{
    if (line >= 1000) {
        const int language = GetSpeechLanguageMask(audio);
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
        audio->SPEECH_SetRequest(0, 0, StoreNarratorHandle, 1, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", PlayNarratorLines__FP8cBXAudioi);
#ifdef SKIP_ASM
// Speaks the sentences of line id.
// Descriptive name: Requests the narrator lines listed under this id.
void PlayNarratorLines(cBXAudio* audio, int id)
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
                AddNarratorLine(audio, sentence);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", PopPlayedNarratorLines__FP8cBXAudio);
#ifdef SKIP_ASM
// Drops the queued handles that are finished and returns how many, or 1 when none was queued.
// Descriptive name: Removes the narrator lines that have been played from the queue and returns how many there were.
int PopPlayedNarratorLines(cBXAudio* audio)
{
    if (!audio->Unknown7DBC || Empty(audio->Unknown7DBC)) {
        return 1;
    }
    int count = 0;
    while ((!Empty(audio->Unknown7DBC) && audio->STREAM_IsRequestedDequeued(audio->Unknown7DBC->Array[audio->Unknown7DBC->Tail])) ||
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
    if (D_0032B390.Roster.Unknown320 == 4 && D_0032B390.getHeat() == 0) {
        int track = GetTrackBit() | 0x400;
        const int speaker = GetSpeakerBit(rider->Unknown464->Unknown64);
        const int language = GetSpeechLanguageMask(audio);
        int others = 0;
        switch (kind) {
        case 0:
            others = 0x2000;
            break;
        case 1:
            for (int i = 0; i < 12; i++) {
                if (gpAggressionManager->getRelation(rider->Unknown464->Unknown38, i) == 2) {
                    others |= func_00230880(i);
                }
            }
            break;
        case 2:
            for (int i = 0; i < 12; i++) {
                if (gpAggressionManager->getRelation(rider->Unknown464->Unknown38, i) == 1) {
                    others |= func_00230880(i);
                }
            }
            break;
        }
        func_0022FF28(track, others, speaker, language);
        audio->SPEECH_SetRequest(0, 0, 0, 1, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", IsNarratorPlaying__FP8cBXAudio);
#ifdef SKIP_ASM
// Descriptive name: Tells whether the narrator is speaking.
int IsNarratorPlaying(cBXAudio* audio)
{
    int handle = audio->STREAM_GetCurrActiveSampleHandle(audio->SPEECH_GetStreamHandle(0));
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

INCLUDE_ASM("_Unknown/tu_002307F0", StopNarrator__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopNarrator()
{
    int handle = STREAM_GetCurrActiveSampleHandle(SPEECH_GetStreamHandle(0));
    if (handle >= 0) {
        cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle, static_cast<eMonitorType>(3));
        if (instance && reinterpret_cast<int>(instance->mPtr) == 1) {
            ClearAndPurge(0);
            if (Unknown7DBC) {
                Unknown7DBC->Tail = Unknown7DBC->Head;
            }
        }
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A26E8);

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A26F0);

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A26F8);

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A2700);

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A2708);

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A2720);

INCLUDE_ASM("_Unknown/tu_002307F0", SayLessonLine__8cBXAudioi);
#ifdef SKIP_ASM
// 92.5%, see doc/problematic_functions.md
void cBXAudio::SayLessonLine(int value)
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
        func_00230388(event, GetSpeechLanguageMask(this), 1);
        SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayPointDistribution__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SayPointDistribution(int index)
{
    int which = D_003A2750[index];
    func_00230400(which, GetSpeechLanguageMask(this));
    SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
}
#endif

// Which entry each index takes.
extern const int D_003A2750[10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200,
};

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A2778);

INCLUDE_ASM("_Unknown/tu_002307F0", SayEventResult__FP8cBXAudio);
#ifdef SKIP_ASM
// Introduces the riders once, before a race or a show-off.
int SayEventResult(cBXAudio* audio)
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
        return SayRaceResult(audio);
    case 3:
    case 5:
        return SayShowoffResult(audio);
    case 6:
    case 7:
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", GetResultBits__FP8cBXAudioi);
#ifdef SKIP_ASM
// What is worth saying about the results of the rider with character id.
int GetResultBits(cBXAudio* audio, int id)
{
    int result = 0;
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    tAIUnknown3264* results = &D_0032B390.Unknown3264;
    for (int i = 0; i < roster->Count; i++) {
        if (roster->Entries[i].Unknown65 == id) {
            tAIUnknown3294* rider = &results->Unknown30[i];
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

INCLUDE_ASM("_Unknown/tu_002307F0", SayRaceResult__FP8cBXAudio);
#ifdef SKIP_ASM
// Introduces the first player's rider and its place.
int SayRaceResult(cBXAudio* audio)
{
    if (audio->Unknown7DCC & 1) {
        return 0;
    }
    if (audio->ReplayMode()) {
        return 0;
    }
    int place = -1;
    int id = -1;
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    tAIUnknown3264* results = &D_0032B390.Unknown3264;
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
    tHiScoreRecord* records = D_0032ECA0;
    for (int i = 0; records[i].Unknown00 >= 0; i++) {
        if (records[i].Unknown00 == id) {
            known = 2;
            break;
        }
    }
    known |= 4;
    const int language = GetSpeechLanguageMask(audio);
    const int record = GetResultBits(audio, id);
    func_0022FFB0(position, known, language, record, 1);
    if (D_0032B390.Roster.Unknown320 == 4 && D_0032B390.getHeat() == 2) {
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
    audio->SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
    audio->Unknown7DCC |= 1;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayShowoffResult__FP8cBXAudio);
#ifdef SKIP_ASM

int SayShowoffResult(cBXAudio* audio)
{
    if (audio->Unknown7DCC & 1) {
        return 0;
    }
    if (audio->ReplayMode()) {
        return 0;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Count >= 2) {
        return 0;
    }
    int id = roster->Entries[0].Unknown65;
    int place = getShowoffMedal(D_0032B390.Unknown3264.Unknown30[0].Unknown7C, roster->Unknown31C);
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
    const int language = GetSpeechLanguageMask(audio);
    int record = GetResultBits(audio, id) & 0x3C0;
    audio->ClearAndPurge(0);
    func_00230500(medal, 3, language, record, 0x11, 1);
    audio->SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
    audio->Unknown7DCC |= 1;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayResultsScreen__8cBXAudio);
#ifdef SKIP_ASM
// Sums up the race once it is over.
void cBXAudio::SayResultsScreen()
{
    if (Unknown7DCC & 0x10) {
        return;
    }
    Unknown7DCC |= 0x10;
    if (SayEventResult(this)) {
        func_00230610(2);
        SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
    }
    tAIUnknownTable* table = &D_0032B390;
    const int language = GetSpeechLanguageMask(this);
    int kind = 2;
    tAIUnknownRoster* roster = table->getRoster();
    tAIUnknown3264* results = &table->Unknown3264;
    if (roster->Unknown320 == 4) {
        int id = -1;
        int found = 0;
        for (int i = 0; i < D_0032B390.Roster.Count; i++) {
            int current = D_0032B390.getRoster()->Entries[results->Unknown00[i]].Unknown65;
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
            int round = D_0032B390.getHeat();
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
            SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
            int best = 0;
            int player = 0;
            for (int i = 0; i < D_0032B390.Roster.Count; i++) {
                int other = D_0032B390.getRoster()->Entries[i].Unknown65;
                if (other >= 0) {
                    player += other < id;
                }
            }
            int count = D_0032B390.Roster.Count / 2;
            if (round == 2) {
                count = D_0032B390.Roster.Count;
            }
            int most = 2;
            for (int i = 0; i < count; i++) {
                int entry = results->Unknown00[i];
                int value = results->Unknown30[entry].UnknownB4[player];
                if (value >= most) {
                    most = value;
                    best = GetSpeakerBit(D_0032B390.Roster.Entries[entry].Unknown38);
                }
            }
            if (best) {
                if (!SPEECH_IsReady(0)) {
                    func_00230610(2);
                    SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
                }
                func_00230168(best, language);
                SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
            }
        }
    } else if (roster->Unknown320 == 5) {
        // 0 to 2 are the medals, 3 is none. The match needs the named result (98.3% with the call in the test).
        bool medal = getShowoffMedal(results->Unknown30[0].Unknown7C, roster->Unknown31C) != 3;
        if (medal) {
            func_00230240(0x11, 4, language, kind);
            SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
        }
    }
    SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayNextRace__8cBXAudio);
#ifdef SKIP_ASM
// Tells the crowd's favour before the race: how many of the others like or dislike the first player's rider.
// 97.3%, see doc/problematic_functions.md
void cBXAudio::SayNextRace()
{
    SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if ((roster->Unknown320 == 4 || roster->Unknown320 == 2) && D_0032B390.countPlayers() < 2) {
        if (!SPEECH_IsReady(0)) {
            func_00230610(2);
            SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
        }
        const int language = GetSpeechLanguageMask(this);
        int id = static_cast<signed char>(*D_0032B390.func_00164318(0));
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
                const tAIUnknownEntry20& opinion = roster->Entries[i].Unknown20[entry];
                float feeling = opinion.Unknown0;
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
        SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayNewRecord__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SayNewRecord(int seconds)
{
    if (!SayEventResult(this)) {
        const int language = GetSpeechLanguageMask(this);
        int event = 1;
        int which = 1;
        switch (D_0032DE8C) {
        case 3:
        case 5:
            event |= 0x10;
            if (seconds < 10) {
                which = 5;
            }
            break;
        case 4:
            event |= 2;
        case 2:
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
        SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayUnlocked__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayUnlocked()
{
    if (SayEventResult(this)) {
        func_00230610(2);
        SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
    }
    const int language = GetSpeechLanguageMask(this);
    int count = gNumPrizes;
    const tAIUnknown335400* entries = gPrizes;
    for (int i = 0; i < count; i++) {
        if (entries[i].Unknown04 < 0) {
            continue;
        }
        if (entries[i].Unknown04 < 3) {
            int track = 0;
            switch (entries[i].Unknown08) {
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
    SPEECH_SetRequest(0, 0, 0, 0, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayTrick__8cBXAudioP8cBoarderPC13tTrickNameDefi);
#ifdef SKIP_ASM
// Announces a trick, and describes it when Unknown6E00 is still 0. The original assigns lineB again at the end without
// using it: the second name is never spoken, but its jump table is in the game.
// 98.4%, see doc/problematic_functions.md
void cBXAudio::SayTrick(cBoarder* rider, const tTrickNameDef* trick, int points)
{
    if (!ReplayMode() && Unknown6E04 && rider->Unknown418 < 0) {
        int kind = 2;
        while (kind >= 0 && points < D_003A38E8[kind]) {
            kind--;
        }
        if (ShouldSay(this, kind)) {
            func_0022E8F8(4, 2, 2, points < 4000 ? 1 : 2);
            if (Unknown6E00 == 0) {
                int mask24 = 0;
                int mask10 = 0;
                int mask14 = 0;
                int mask18 = 0;
                int mask1C = 0;
                int mask20 = 0;
                int lineA = -1;
                int lineB = -1;
                switch (trick->takeoff) {
                case 0:
                    mask14 = 2;
                    break;
                case 1:
                    mask14 = 2;
                    break;
                case 2:
                    mask14 = 1;
                    break;
                case 3:
                    mask14 = 1;
                    break;
                }
                if (trick->railSpin || trick->rail || trick->spin || trick->flip ||
                    trick->special || trick->grab) {
                    switch (trick->orient) {
                    case 0:
                        break;
                    case 1:
                        mask24 = 1;
                        break;
                    case 2:
                        mask24 = 2;
                        break;
                    }
                    switch (trick->rail) {
                    case 0:
                        mask14 = 2;
                        break;
                    case 1:
                        mask14 = 4;
                        mask24 |= 4;
                        break;
                    case 2:
                        mask14 = 1;
                        mask24 |= 4;
                        break;
                    case 3:
                        mask14 = 1;
                        mask24 |= 4;
                        break;
                    case 4:
                        mask14 = 1;
                        mask24 |= 4;
                        break;
                    }
                    switch (trick->spin) {
                    case 0:
                        mask10 = 0x1;
                        break;
                    case 1:
                        mask10 = 0x2;
                        break;
                    case 2:
                        mask10 = 0x4;
                        break;
                    case 3:
                        mask10 = 0x8;
                        break;
                    case 4:
                        mask10 = 0x10;
                        break;
                    case 5:
                        mask10 = 0x20;
                        break;
                    case 6:
                        mask10 = 0x40;
                        break;
                    case 7:
                        mask10 = 0x80;
                        break;
                    case 8:
                        mask10 = 0x100;
                        break;
                    case 9:
                        mask10 = 0x200;
                        break;
                    case 10:
                        mask10 = 0x400;
                        break;
                    }
                    switch (trick->reps) {
                    case 0:
                        mask20 = 1;
                        break;
                    case 1:
                        mask20 = 2;
                        break;
                    case 2:
                        mask20 = 4;
                        break;
                    case 3:
                        mask20 = 8;
                        break;
                    }
                    switch (trick->flip) {
                    case 0:
                        break;
                    case 1:
                        mask18 = 1;
                        break;
                    case 2:
                        mask18 = 2;
                        break;
                    case 3:
                        mask1C = 1;
                        break;
                    case 4:
                        mask1C = 2;
                        break;
                    }
                    switch (trick->grab) {
                    case 0:
                        break;
                    case 101:
                        lineA = 0x1E;
                        break;
                    case 1:
                        lineA = 0xF;
                        break;
                    case 2:
                        lineA = 0x15;
                        break;
                    case 3:
                        lineA = 0x10;
                        break;
                    case 4:
                        lineA = 0x2C;
                        break;
                    case 5:
                        lineA = 0x19;
                        break;
                    case 6:
                        lineA = 0x7;
                        break;
                    case 7:
                        lineA = 0x11;
                        break;
                    case 8:
                        lineA = 0x4;
                        break;
                    case 9:
                        lineA = 0xA;
                        break;
                    case 10:
                        lineA = 0x12;
                        break;
                    case 11:
                        lineA = 0x13;
                        break;
                    case 12:
                        lineA = 0x5;
                        break;
                    case 13:
                        lineA = 0x3;
                        break;
                    case 14:
                        lineA = 0x1;
                        break;
                    case 15:
                        lineA = 0x16;
                        break;
                    case 16:
                        lineA = 0x17;
                        break;
                    case 17:
                        lineA = 0xB;
                        break;
                    case 18:
                        lineA = 0x9;
                        break;
                    case 19:
                        lineA = 0x68;
                        break;
                    case 20:
                        lineA = 0xC;
                        break;
                    case 21:
                        lineA = 0x18;
                        break;
                    case 22:
                        lineA = 0x8;
                        break;
                    case 23:
                        lineA = 0x6;
                        break;
                    case 24:
                        lineA = 0x14;
                        break;
                    case 25:
                        lineA = 0xE;
                        break;
                    case 26:
                        lineA = 0x2;
                        break;
                    case 27:
                        lineA = 0x6F;
                        break;
                    case 28:
                        lineA = 0x70;
                        break;
                    case 29:
                        lineA = 0x23;
                        break;
                    case 30:
                        lineA = 0x71;
                        break;
                    case 31:
                        lineA = 0x72;
                        break;
                    case 32:
                        lineA = 0x73;
                        break;
                    case 33:
                        lineA = 0x74;
                        break;
                    case 34:
                        lineA = 0x75;
                        break;
                    case 35:
                        lineA = 0x76;
                        break;
                    case 36:
                        lineA = 0x77;
                        break;
                    case 37:
                        lineA = 0x78;
                        break;
                    case 38:
                        lineA = 0x79;
                        break;
                    case 39:
                        lineA = 0x7A;
                        break;
                    case 40:
                        lineA = 0x7B;
                        break;
                    case 41:
                        lineA = 0x7C;
                        break;
                    case 42:
                        lineA = 0x7D;
                        break;
                    case 43:
                        lineA = 0x7E;
                        break;
                    case 44:
                        lineA = 0x7F;
                        break;
                    case 45:
                        lineA = 0x80;
                        break;
                    case 46:
                        lineA = 0x81;
                        break;
                    case 47:
                        lineA = 0x82;
                        break;
                    case 48:
                        lineA = 0x83;
                        break;
                    case 49:
                        lineA = 0x84;
                        break;
                    case 50:
                        lineA = 0x85;
                        break;
                    case 51:
                        lineA = 0x86;
                        break;
                    case 52:
                        lineA = 0x87;
                        break;
                    case 53:
                        lineA = 0x88;
                        break;
                    case 54:
                        lineA = 0x89;
                        break;
                    case 55:
                        lineA = 0x8A;
                        break;
                    case 56:
                        lineA = 0x8B;
                        break;
                    case 57:
                        lineA = 0x8C;
                        break;
                    case 58:
                        lineA = 0x8D;
                        break;
                    case 59:
                        lineA = 0x8E;
                        break;
                    case 60:
                        lineA = 0x8F;
                        break;
                    case 61:
                        lineA = 0x90;
                        break;
                    case 62:
                        lineA = 0x91;
                        break;
                    case 63:
                        lineA = 0x92;
                        break;
                    case 64:
                        lineA = 0x93;
                        break;
                    case 65:
                        lineA = 0x94;
                        break;
                    case 66:
                        lineA = 0x95;
                        break;
                    case 67:
                        lineA = 0x96;
                        break;
                    case 68:
                        lineA = 0x97;
                        break;
                    case 69:
                        lineA = 0x98;
                        break;
                    case 70:
                        lineA = 0x99;
                        break;
                    case 71:
                        lineA = 0x9A;
                        break;
                    case 72:
                        lineA = 0x9B;
                        break;
                    case 73:
                        lineA = 0x9C;
                        break;
                    case 74:
                        lineA = 0x9D;
                        break;
                    case 75:
                        lineA = 0x9E;
                        break;
                    case 76:
                        lineA = 0x9F;
                        break;
                    case 77:
                        lineA = 0xA0;
                        break;
                    case 78:
                        lineA = 0xA1;
                        break;
                    case 79:
                        lineA = 0xA2;
                        break;
                    case 80:
                        lineA = 0xA3;
                        break;
                    case 81:
                        lineA = 0xA4;
                        break;
                    case 82:
                        lineA = 0xA5;
                        break;
                    case 83:
                        lineA = 0xA6;
                        break;
                    case 84:
                        lineA = 0xA7;
                        break;
                    case 85:
                        lineA = 0xA8;
                        break;
                    case 86:
                        lineA = 0xA9;
                        break;
                    case 87:
                        lineA = 0xAA;
                        break;
                    case 88:
                        lineA = 0xAB;
                        break;
                    case 89:
                        lineA = 0xAC;
                        break;
                    case 90:
                        lineA = 0xAD;
                        break;
                    case 91:
                        lineA = 0xAE;
                        break;
                    case 92:
                        lineA = 0xAF;
                        break;
                    case 93:
                        lineA = 0xB0;
                        break;
                    case 94:
                        lineA = 0xB1;
                        break;
                    case 95:
                        lineA = 0xB2;
                        break;
                    case 96:
                        lineA = 0xB3;
                        break;
                    case 97:
                        lineA = 0xB4;
                        break;
                    case 98:
                        lineA = 0xB5;
                        break;
                    case 99:
                        lineA = 0xB6;
                        break;
                    case 100:
                        lineA = 0xB7;
                        break;
                    }
                    switch (trick->special) {
                    case 1:
                        lineB = 0x67;
                        break;
                    case 2:
                        lineB = 0x69;
                        break;
                    case 3:
                        lineB = 0x6A;
                        break;
                    case 4:
                        lineB = 0x6B;
                        break;
                    case 5:
                        lineB = 0x6C;
                        break;
                    case 6:
                        lineB = 0x48;
                        break;
                    case 7:
                        lineB = 0x44;
                        break;
                    case 8:
                        lineB = 0x45;
                        break;
                    case 9:
                        lineB = 0x3A;
                        break;
                    case 10:
                        lineB = 0x46;
                        break;
                    case 11:
                        lineB = 0x49;
                        break;
                    case 12:
                        lineB = 0x24;
                        break;
                    case 13:
                        lineB = 0x3B;
                        break;
                    case 14:
                        lineB = 0x25;
                        break;
                    case 15:
                        lineB = 0x34;
                        break;
                    case 16:
                        lineB = 0x26;
                        break;
                    case 17:
                        lineB = 0x28;
                        break;
                    case 18:
                        lineB = 0x3C;
                        break;
                    case 19:
                        lineB = 0x2F;
                        break;
                    case 20:
                        lineB = 0x41;
                        break;
                    case 21:
                        lineB = 0x35;
                        break;
                    case 22:
                        lineB = 0x36;
                        break;
                    case 23:
                        lineB = 0x42;
                        break;
                    case 24:
                        lineB = 0x40;
                        break;
                    case 25:
                        lineB = 0x47;
                        break;
                    case 26:
                        lineB = 0x4E;
                        break;
                    case 27:
                        lineB = 0x4D;
                        break;
                    case 28:
                        lineB = 0x4C;
                        break;
                    case 29:
                        lineB = 0x4B;
                        break;
                    case 30:
                        lineB = 0x2A;
                        break;
                    case 31:
                        lineB = 0x27;
                        break;
                    case 32:
                        lineB = 0x4F;
                        break;
                    case 33:
                        lineB = 0x37;
                        break;
                    case 34:
                        lineB = 0x38;
                        break;
                    case 35:
                        lineB = 0x31;
                        break;
                    case 36:
                        lineB = 0x2E;
                        break;
                    case 37:
                        lineB = 0x30;
                        break;
                    case 38:
                        lineB = 0x3D;
                        break;
                    case 39:
                        lineB = 0x3F;
                        break;
                    case 40:
                        lineB = 0x3E;
                        break;
                    case 41:
                        lineB = 0x4A;
                        break;
                    case 42:
                        lineB = 0x43;
                        break;
                    case 43:
                        lineB = 0x29;
                        break;
                    case 0:
                    case 44:
                        lineB = -1;
                        break;
                    }
                    if (trick->special == 44) {
                        lineB = 0x3D;
                    }
                    if (trick->postSpin) {
                        switch (trick->postSpin) {
                        case 0:
                            mask10 = 0x1;
                            break;
                        case 1:
                            mask10 = 0x2;
                            break;
                        case 2:
                            mask10 = 0x4;
                            break;
                        case 3:
                            mask10 = 0x8;
                            break;
                        case 4:
                            mask10 = 0x10;
                            break;
                        case 5:
                            mask10 = 0x20;
                            break;
                        case 6:
                            mask10 = 0x40;
                            break;
                        case 7:
                            mask10 = 0x80;
                            break;
                        case 8:
                            mask10 = 0x100;
                            break;
                        case 9:
                            mask10 = 0x200;
                            break;
                        case 10:
                            mask10 = 0x400;
                            break;
                        }
                    }
                    Unknown6E04 = func_0022E6A8(mask10, mask14, mask18, mask1C, mask20, lineA, lineB, mask24);
                    if (Unknown6E04) {
                        Unknown6E00++;
                        if (trick->lateGrab) {
                            lineA = -1;
                            switch (trick->lateGrab) {
                            case 0:
                                break;
                            case 101:
                                lineA = 0x1E;
                                break;
                            case 1:
                                lineA = 0xF;
                                break;
                            case 2:
                                lineA = 0x15;
                                break;
                            case 3:
                                lineA = 0x10;
                                break;
                            case 4:
                                lineA = 0x2C;
                                break;
                            case 5:
                                lineA = 0x19;
                                break;
                            case 6:
                                lineA = 0x7;
                                break;
                            case 7:
                                lineA = 0x11;
                                break;
                            case 8:
                                lineA = 0x4;
                                break;
                            case 9:
                                lineA = 0xA;
                                break;
                            case 10:
                                lineA = 0x12;
                                break;
                            case 11:
                                lineA = 0x13;
                                break;
                            case 12:
                                lineA = 0x5;
                                break;
                            case 13:
                                lineA = 0x3;
                                break;
                            case 14:
                                lineA = 0x1;
                                break;
                            case 15:
                                lineA = 0x16;
                                break;
                            case 16:
                                lineA = 0x17;
                                break;
                            case 17:
                                lineA = 0xB;
                                break;
                            case 18:
                                lineA = 0x9;
                                break;
                            case 19:
                                lineA = 0x68;
                                break;
                            case 20:
                                lineA = 0xC;
                                break;
                            case 21:
                                lineA = 0x18;
                                break;
                            case 22:
                                lineA = 0x8;
                                break;
                            case 23:
                                lineA = 0x6;
                                break;
                            case 24:
                                lineA = 0x14;
                                break;
                            case 25:
                                lineA = 0xE;
                                break;
                            case 26:
                                lineA = 0x2;
                                break;
                            case 27:
                                lineA = 0x6F;
                                break;
                            case 28:
                                lineA = 0x70;
                                break;
                            case 29:
                                lineA = 0x23;
                                break;
                            case 30:
                                lineA = 0x71;
                                break;
                            case 31:
                                lineA = 0x72;
                                break;
                            case 32:
                                lineA = 0x73;
                                break;
                            case 33:
                                lineA = 0x74;
                                break;
                            case 34:
                                lineA = 0x75;
                                break;
                            case 35:
                                lineA = 0x76;
                                break;
                            case 36:
                                lineA = 0x77;
                                break;
                            case 37:
                                lineA = 0x78;
                                break;
                            case 38:
                                lineA = 0x79;
                                break;
                            case 39:
                                lineA = 0x7A;
                                break;
                            case 40:
                                lineA = 0x7B;
                                break;
                            case 41:
                                lineA = 0x7C;
                                break;
                            case 42:
                                lineA = 0x7D;
                                break;
                            case 43:
                                lineA = 0x7E;
                                break;
                            case 44:
                                lineA = 0x7F;
                                break;
                            case 45:
                                lineA = 0x80;
                                break;
                            case 46:
                                lineA = 0x81;
                                break;
                            case 47:
                                lineA = 0x82;
                                break;
                            case 48:
                                lineA = 0x83;
                                break;
                            case 49:
                                lineA = 0x84;
                                break;
                            case 50:
                                lineA = 0x85;
                                break;
                            case 51:
                                lineA = 0x86;
                                break;
                            case 52:
                                lineA = 0x87;
                                break;
                            case 53:
                                lineA = 0x88;
                                break;
                            case 54:
                                lineA = 0x89;
                                break;
                            case 55:
                                lineA = 0x8A;
                                break;
                            case 56:
                                lineA = 0x8B;
                                break;
                            case 57:
                                lineA = 0x8C;
                                break;
                            case 58:
                                lineA = 0x8D;
                                break;
                            case 59:
                                lineA = 0x8E;
                                break;
                            case 60:
                                lineA = 0x8F;
                                break;
                            case 61:
                                lineA = 0x90;
                                break;
                            case 62:
                                lineA = 0x91;
                                break;
                            case 63:
                                lineA = 0x92;
                                break;
                            case 64:
                                lineA = 0x93;
                                break;
                            case 65:
                                lineA = 0x94;
                                break;
                            case 66:
                                lineA = 0x95;
                                break;
                            case 67:
                                lineA = 0x96;
                                break;
                            case 68:
                                lineA = 0x97;
                                break;
                            case 69:
                                lineA = 0x98;
                                break;
                            case 70:
                                lineA = 0x99;
                                break;
                            case 71:
                                lineA = 0x9A;
                                break;
                            case 72:
                                lineA = 0x9B;
                                break;
                            case 73:
                                lineA = 0x9C;
                                break;
                            case 74:
                                lineA = 0x9D;
                                break;
                            case 75:
                                lineA = 0x9E;
                                break;
                            case 76:
                                lineA = 0x9F;
                                break;
                            case 77:
                                lineA = 0xA0;
                                break;
                            case 78:
                                lineA = 0xA1;
                                break;
                            case 79:
                                lineA = 0xA2;
                                break;
                            case 80:
                                lineA = 0xA3;
                                break;
                            case 81:
                                lineA = 0xA4;
                                break;
                            case 82:
                                lineA = 0xA5;
                                break;
                            case 83:
                                lineA = 0xA6;
                                break;
                            case 84:
                                lineA = 0xA7;
                                break;
                            case 85:
                                lineA = 0xA8;
                                break;
                            case 86:
                                lineA = 0xA9;
                                break;
                            case 87:
                                lineA = 0xAA;
                                break;
                            case 88:
                                lineA = 0xAB;
                                break;
                            case 89:
                                lineA = 0xAC;
                                break;
                            case 90:
                                lineA = 0xAD;
                                break;
                            case 91:
                                lineA = 0xAE;
                                break;
                            case 92:
                                lineA = 0xAF;
                                break;
                            case 93:
                                lineA = 0xB0;
                                break;
                            case 94:
                                lineA = 0xB1;
                                break;
                            case 95:
                                lineA = 0xB2;
                                break;
                            case 96:
                                lineA = 0xB3;
                                break;
                            case 97:
                                lineA = 0xB4;
                                break;
                            case 98:
                                lineA = 0xB5;
                                break;
                            case 99:
                                lineA = 0xB6;
                                break;
                            case 100:
                                lineA = 0xB7;
                                break;
                            }
                            if (lineA == -1) {
                                switch (trick->lateGrab) {
                                case 1:
                                    lineB = 0x67;
                                    break;
                                case 2:
                                    lineB = 0x69;
                                    break;
                                case 3:
                                    lineB = 0x6A;
                                    break;
                                case 4:
                                    lineB = 0x6B;
                                    break;
                                case 5:
                                    lineB = 0x6C;
                                    break;
                                case 6:
                                    lineB = 0x48;
                                    break;
                                case 7:
                                    lineB = 0x44;
                                    break;
                                case 8:
                                    lineB = 0x45;
                                    break;
                                case 9:
                                    lineB = 0x3A;
                                    break;
                                case 10:
                                    lineB = 0x46;
                                    break;
                                case 11:
                                    lineB = 0x49;
                                    break;
                                case 12:
                                    lineB = 0x24;
                                    break;
                                case 13:
                                    lineB = 0x3B;
                                    break;
                                case 14:
                                    lineB = 0x25;
                                    break;
                                case 15:
                                    lineB = 0x34;
                                    break;
                                case 16:
                                    lineB = 0x26;
                                    break;
                                case 17:
                                    lineB = 0x28;
                                    break;
                                case 18:
                                    lineB = 0x3C;
                                    break;
                                case 19:
                                    lineB = 0x2F;
                                    break;
                                case 20:
                                    lineB = 0x41;
                                    break;
                                case 21:
                                    lineB = 0x35;
                                    break;
                                case 22:
                                    lineB = 0x36;
                                    break;
                                case 23:
                                    lineB = 0x42;
                                    break;
                                case 24:
                                    lineB = 0x40;
                                    break;
                                case 25:
                                    lineB = 0x47;
                                    break;
                                case 26:
                                    lineB = 0x4E;
                                    break;
                                case 27:
                                    lineB = 0x4D;
                                    break;
                                case 28:
                                    lineB = 0x4C;
                                    break;
                                case 29:
                                    lineB = 0x4B;
                                    break;
                                case 30:
                                    lineB = 0x2A;
                                    break;
                                case 31:
                                    lineB = 0x27;
                                    break;
                                case 32:
                                    lineB = 0x4F;
                                    break;
                                case 33:
                                    lineB = 0x37;
                                    break;
                                case 34:
                                    lineB = 0x38;
                                    break;
                                case 35:
                                    lineB = 0x31;
                                    break;
                                case 36:
                                    lineB = 0x2E;
                                    break;
                                case 37:
                                    lineB = 0x30;
                                    break;
                                case 38:
                                    lineB = 0x3D;
                                    break;
                                case 39:
                                    lineB = 0x3F;
                                    break;
                                case 40:
                                    lineB = 0x3E;
                                    break;
                                case 41:
                                    lineB = 0x4A;
                                    break;
                                case 42:
                                    lineB = 0x43;
                                    break;
                                case 43:
                                    lineB = 0x29;
                                    break;
                                case 0:
                                case 44:
                                    lineB = -1;
                                    break;
                                }
                            }
                            func_0022E778(lineA);
                        }
                    }
                }
            }
        }
        if (ShouldSay(this, 0x10) && (D_0032DE8C == 5 || D_0032DE8C == 3)) {
            func_0022F270(1);
        }
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_002307F0", D_003A2CB0);

INCLUDE_ASM("_Unknown/tu_002307F0", SetRoundBits__FPiiii);
#ifdef SKIP_ASM
// Descriptive name: Works out the announcer's speech bits for the event type, round and track.
void SetRoundBits(int* mask, int round, int place, int mode)
{
    switch (mode) {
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
    case 2:
    case 3:
    case 7:
        *mask = 2;
        break;
    case 6:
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
        !audio->ReplayMode() && ShouldSay(audio, 3)) {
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
        ShouldSay(audio, 4) &&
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
        ShouldSay(audio, 0x17) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode()) {
        func_0022F0A0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayEventStart__FP8cBXAudio);
#ifdef SKIP_ASM
// Announces the event and the track.
// Descriptive name: Sends the announcer's speech events for the start of an event, by its type, track and round.
void SayEventStart(cBXAudio* audio)
{
    if (!ShouldSay(audio, 5)) {
        return;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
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
        switch (D_0032B390.getRoster()->Unknown31C) {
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
        SetRoundBits(&round, D_0032B390.getHeat(), D_0032B390.getRoster()->Unknown31C,
                      D_0032B390.getRoster()->Unknown320);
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
        ShouldSay(this, 0x11) &&
        opponent->Unknown41C == 1) {
        func_0022F128();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233740__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00233740(cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        !ReplayMode() &&
        D_0032DE8C != 6 &&
        ShouldSay(this, 0x12) &&
        rider == GetFocusRider(-1)) {
        func_0022F2F8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002337C8__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: sayEvent4C. The return value it passes on is why retail doesn't end with a tail call (82.5% with
// the call in place).
static inline int sayEvent4C()
{
    return func_0022F068();
}

void cBXAudio::func_002337C8(cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        !ReplayMode() &&
        D_0032DE8C != 6 &&
        ShouldSay(this, 0x13) &&
        rider == GetFocusRider(-1) &&
        rider->Unknown5820.Unknown74.Unknown14 < 6) {
        sayEvent4C();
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
        ShouldSay(audio, 0x14) &&
        rider == audio->GetFocusRider(-1)) {
        int relation = gpAggressionManager->getRelation(rider->Unknown464->Unknown38, opponent->Unknown464->Unknown38);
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

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233950__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::func_00233950(cBoarder* rider, int which)
{
    if (rider->Unknown418 < 0 &&
        !ReplayMode() &&
        D_0032DE8C != 6 &&
        ShouldSay(this, 0x15) &&
        !(rider->Velocity.Vector.Z < 30.0f * 44.704f) &&
        rider == GetFocusRider(-1)) {
        func_0022EC40(which == 1 ? 2 : 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayFinishLine__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayFinishLine(cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        !ReplayMode() &&
        D_0032DE8C != 6 &&
        rider == GetFocusRider(-1) &&
        Unknown6E50 &&
        ShouldSay(this, 0x16)) {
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

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233BA0__8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
// Descriptive name: sayTrickEvent, like sayEvent4C (96.3% with the call in place).
static inline int sayTrickEvent(const int& player, const int& trick, const int& size)
{
    return func_0022EF28(player, trick, size);
}

void cBXAudio::func_00233BA0(cBoarder* rider, int count, int kind)
{
    if (rider->Unknown418 < 0 &&
        ShouldSay(this, 6) &&
        D_0032DE8C != 6 &&
        !ReplayMode() &&
        cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88 >= 2 &&
        rider == GetFocusRider(-1)) {
        int player = 0;
        if (reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown14) == rider) {
            player = 1;
        } else if (reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->func_00181D40(1)->Unknown14) == rider) {
            player = 2;
        }
        int trick;
        func_00233AB0(&trick, count, kind);
        sayTrickEvent(player, trick, func_00233B70(rider));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233CB8__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: sayEvent2C, like sayEvent4C (80.1% with the call in place).
static inline int sayEvent2C()
{
    return func_0022EB30();
}

void func_00233CB8(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        ShouldSay(audio, 7) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode() &&
        rider == audio->GetFocusRider(-1)) {
        sayEvent2C();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayWipeout__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayWipeout(cBoarder* rider)
{
    if (rider->Unknown418 < 0 && !ReplayMode()) {
        tAIUnknownRoster* roster = D_0032B390.getRoster();
        if (roster->Unknown320 != 6 && rider == GetFocusRider(-1)) {
            if (ShouldSay(this, 8)) {
                func_0022EBB8(func_00233B70(rider));
            }
            if (ShouldSay(this, 0x10) && (roster->Unknown320 == 5 || roster->Unknown320 == 3)) {
                func_0022F270(2);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayTurboUse__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayTurboUse(cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        ShouldSay(this, 9) &&
        D_0032DE8C != 6 &&
        !ReplayMode()) {
        func_0022EE38(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233E78__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00233E78(cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        ShouldSay(this, 0xA) &&
        D_0032DE8C != 6 &&
        !ReplayMode()) {
        func_0022ECE0(2);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233EE0__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00233EE0(cBoarder* rider)
{
    if (rider->Unknown418 < 0 && !ReplayMode()) {
        tAIUnknownRoster* roster = D_0032B390.getRoster();
        if (roster->Unknown320 != 6 && rider->Unknown41C == 1) {
            Unknown6E6C[rider->Unknown38]++;
            if (rider == GetFocusRider(-1) && ShouldSay(this, 0xB) && roster->Unknown320 >= 2 &&
                roster->Unknown320 < 6) {
                func_0022ED30(1, (1 << (Unknown6E6C[rider->Unknown38] + 1)) | 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayTenSecondsLeft__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void SayTenSecondsLeft(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        ShouldSay(audio, 0xC) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode()) {
        func_0022EDC8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayTimeUp__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayTimeUp()
{
    if (ShouldSay(this, 0xD) &&
        D_0032DE8C != 6 &&
        !ReplayMode()) {
        func_0022EE00();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002340B8__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_002340B8(cBXAudio* audio, cBoarder* rider)
{
    if (!audio->ReplayMode() && rider->Unknown41C == 1) {
        audio->SFX_Begin(0, 0x73);
        audio->OPTS_VolControl(audio->GetCurrAppliedVolumePtr(4));
        audio->SFX_End();
        func_0022EE88(2);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234308__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00234308(cBXAudio* audio, cBoarder* rider)
{
    if (!audio->ReplayMode() && rider->Unknown41C == 1) {
        audio->SFX_Begin(0, 0x72);
        audio->OPTS_VolControl(audio->GetCurrAppliedVolumePtr(4));
        audio->SFX_End();
        func_0022EED8(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234558__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::func_00234558(cBoarder* rider, int which)
{
    if (!ReplayMode() &&
        rider->Unknown418 < 0 &&
        rider->Unknown41C == 1 &&
        D_0032DE8C != 6 &&
        ShouldSay(this, 0xE)) {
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

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234610__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::func_00234610(cBoarder* rider, int)
{
    if (!ReplayMode() &&
        rider->Unknown418 < 0 &&
        rider->Unknown41C == 1 &&
        D_0032DE8C != 6 &&
        ShouldSay(this, 0xF)) {
        func_0022F238();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", GetRiderSpeakerBit__FP8cBoarder);
#ifdef SKIP_ASM
// The rider's character as the speaker of a sentence.
int GetRiderSpeakerBit(cBoarder* rider)
{
    switch (rider->Unknown464->Unknown64) {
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

INCLUDE_ASM("_Unknown/tu_002307F0", GetRiderSubjectBit__FP8cBoarder);
#ifdef SKIP_ASM
// The rider's character as the one spoken to.
int GetRiderSubjectBit(cBoarder* rider)
{
    switch (rider->Unknown464->Unknown64) {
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

INCLUDE_ASM("_Unknown/tu_002307F0", PositionChangeSpeech__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// Two riders near each other meet: one of them talks to the other.
void cBXAudio::PositionChangeSpeech(cBoarder* rider, cBoarder* opponent)
{
    if (cAppMan::TheAppMan->Unknown730->Unknown1C->Tick - Unknown7DDC < 600) {
        return;
    }
    if (rider->Unknown418 >= 0 || opponent->Unknown418 >= 0) {
        return;
    }
    cBoarder* focus = GetFocusRider(-1);
    if ((rider->Unknown41C == 1 || opponent->Unknown41C == 1 || rider == focus || opponent == focus) &&
        SPEECH_IsReady(1)) {
        int view = CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius);
        if (view >= 0 && view == CameraInRange(static_cast<const t4Vector&>(opponent->Position), gRiderHearingRadius)) {
            int riderTalks = 0;
            int opponentTalks = 0;
            if (rider->Unknown41C == 1 || rider == focus) {
                riderTalks = 1;
            } else if (gpAggressionManager->getRelation(rider->Unknown464->Unknown38, opponent->Unknown464->Unknown38) == 1 ||
                       (rider->Slots[opponent->Unknown460].Unknown10 > 60.0f &&
                        rider->Slots[opponent->Unknown460].Unknown1C > 0)) {
                riderTalks = 1;
            }
            if (opponent->Unknown41C == 1 || opponent == focus) {
                opponentTalks = 1;
            } else if (gpAggressionManager->getRelation(opponent->Unknown464->Unknown38, rider->Unknown464->Unknown38) == 1 ||
                       opponent->Slots[rider->Unknown460].Unknown10 > 60.0f) {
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
                fSinCos(opponent->PathHeading, &sine, &cosine);
                t3Vector direction(cosine, sine, 0.0f);
                float speed = Dot(direction, rider->Velocity) - Dot(direction, opponent->Velocity);
                if (speed > 15.0f * 44.704f && speed < 40.0f * 44.704f) {
                    if (riderFirst) {
                        int close = func_00234C38(this, rider, opponent);
                        int speaker = GetRiderSpeakerBit(rider);
                        int listener = GetRiderSubjectBit(opponent);
                        if (close) {
                            func_0022F390(speaker, listener);
                        } else {
                            func_0022F3F0(speaker, listener);
                        }
                        SPEECH_SetRequest(1, &rider->Position, 0, rider->Unknown464->Unknown64, 0.0f);
                    } else {
                        int close = func_00234C38(this, opponent, rider);
                        int speaker = GetRiderSpeakerBit(opponent);
                        int listener = GetRiderSubjectBit(rider);
                        if (close) {
                            func_0022F450(speaker, listener);
                        } else {
                            func_0022F4B0(speaker, listener);
                        }
                        SPEECH_SetRequest(1, &opponent->Position, 0, opponent->Unknown464->Unknown64, 0.0f);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", PurgeSpeechIfPlaying__FP8cBXAudioi);
#ifdef SKIP_ASM
// Stops the riders' channel if `speaker` is the one speaking; whether the channel is free.
// Descriptive name: Stops the riders' speech if this character is speaking.
int PurgeSpeechIfPlaying(cBXAudio* audio, int speaker)
{
    int handle = audio->STREAM_GetCurrActiveSampleHandle(audio->SPEECH_GetStreamHandle(1));
    if (handle < 0) {
        return 1;
    }
    cBankMonitorInstance* instance = audio->BANKMONITOR_GetHandle(handle, static_cast<eMonitorType>(3));
    if (instance && reinterpret_cast<int>(instance->mPtr) == speaker) {
        audio->ClearAndPurge(1);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234C38__FP8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
int func_00234C38(cBXAudio* audio, cBoarder* rider, cBoarder* opponent)
{
    int relation = gpAggressionManager->getRelation(rider->Unknown464->Unknown38, opponent->Unknown464->Unknown38);
    int result = 0;
    switch (relation) {
    case 0:
    case 1:
        if ((rider->Unknown118 && rider->Unknown120 == opponent->Unknown460) ||
            rider->Slots[opponent->Unknown460].Unknown10 > 60.0f) {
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

INCLUDE_ASM("_Unknown/tu_002307F0", PlayBumpSpeech__FP8cBXAudioP8cBoarderT1ii);
#ifdef SKIP_ASM
// One rider knocks the other down.
// Descriptive name: Lets one of two riders speak after one hits the other.
void PlayBumpSpeech(cBXAudio* audio, cBoarder* rider, cBoarder* opponent, int hard, int quiet)
{
    if (rider->Unknown418 >= 0 || opponent->Unknown418 >= 0) {
        return;
    }
    PurgeSpeechIfPlaying(audio, opponent->Unknown464->Unknown64);
    if (!audio->SPEECH_IsReady(1)) {
        return;
    }
    int opponentHeard = audio->CameraInRange(static_cast<const t4Vector&>(opponent->Position), gRiderHearingRadius) >= 0;
    int riderHeard = audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0;
    if (!opponentHeard && !riderHeard) {
        return;
    }
    if (quiet && opponentHeard) {
        audio->func_00235090(opponent);
        return;
    }
    int opponentTalks = 0;
    if (opponentHeard && riderHeard) {
        opponentTalks = BXrand() & 1;
    } else if (riderHeard) {
        opponentTalks = 0; // already 0; retail has the move too (0x234DD4 and 0x234DE8)
    }
    cBoarder* focus = audio->GetFocusRider(-1);
    if (rider->Unknown41C != 1 && opponent->Unknown41C != 1 && rider != focus && opponent != focus) {
        if (opponentTalks) {
            audio->func_00235090(opponent);
        } else {
            audio->func_00235090(rider);
        }
        return;
    }
    int speaker;
    int line = 0x40;
    t4vect* position;
    int channel;
    if (!opponentTalks) {
        int close = func_00234C38(audio, rider, opponent);
        position = &rider->Position;
        speaker = GetRiderSpeakerBit(rider);
        channel = rider->Unknown464->Unknown64;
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
        position = &opponent->Position;
        channel = 12;
        speaker = GetRiderSpeakerBit(opponent);
        if (close) {
            line |= 4;
        } else {
            line |= 8;
        }
    }
    func_0022FA30(speaker, line);
    audio->SPEECH_SetRequest(1, position, 0, channel, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234F68__FP8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// One rider talks to another.
void func_00234F68(cBXAudio* audio, cBoarder* rider, cBoarder* opponent)
{
    if (rider->Unknown418 < 0 && opponent->Unknown418 < 0 && audio->SPEECH_IsReady(1)) {
        cBoarder* focus = audio->GetFocusRider(-1);
        if (rider->Unknown41C == 1 || opponent->Unknown41C == 1 || rider == focus || opponent == focus) {
            int view = audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius);
            if (view >= 0 && view == audio->CameraInRange(static_cast<const t4Vector&>(opponent->Position), gRiderHearingRadius)) {
                func_0022F330(GetRiderSpeakerBit(rider), GetRiderSubjectBit(opponent));
                audio->SPEECH_SetRequest(1, &rider->Position, 0, rider->Unknown464->Unknown64, 0.0f);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235090__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00235090(cBoarder* rider)
{
    if (rider->Unknown418 < 0) {
        PurgeSpeechIfPlaying(this, rider->Unknown464->Unknown64);
        PurgeSpeechIfPlaying(this, 12);
        if (SPEECH_IsReady(1) && CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            int speaker = GetRiderSpeakerBit(rider);
            int which = 0x40;
            if (BXrand() & 1) {
                func_0022F620(speaker, which);
            } else {
                func_0022F680(speaker, which);
            }
            SPEECH_SetRequest(1, &rider->Position, 0, 13, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235170__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::func_00235170(cBoarder* rider, int which)
{
    if (rider->Unknown418 < 0 && !(rider->AirPredictor.getUnknown44() < 3.0f) &&
        (rider->Unknown41C == 1 || GetFocusRider(-1) == rider) && rider->Unknown418 < 0 && SPEECH_IsReady(1)) {
        int speaker = GetRiderSpeakerBit(rider);
        if (CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            switch (which) {
            case 0:
                func_0022F730(speaker);
                break;
            case 1:
                func_0022F6E0(speaker);
                break;
            }
            SPEECH_SetRequest(1, &rider->Position, 0, rider->Unknown464->Unknown64, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235298__FP8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
void func_00235298(cBXAudio* audio, cBoarder* rider, float amount)
{
    if (rider->Unknown418 < 0 && (rider->Unknown41C == 1 || audio->GetFocusRider(-1) == rider) && audio->SPEECH_IsReady(1)) {
        int speaker = GetRiderSpeakerBit(rider);
        if (audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            if (amount >= 0.65f) {
                func_0022F7D0(speaker);
            } else {
                func_0022F780(speaker);
            }
            audio->SPEECH_SetRequest(1, &rider->Position, 0, rider->Unknown464->Unknown64, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235398__FP8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void func_00235398(cBXAudio* audio, cBoarder* rider, int which)
{
    if (rider->Unknown418 < 0) {
        PurgeSpeechIfPlaying(audio, rider->Unknown464->Unknown64);
        if (audio->SPEECH_IsReady(1) && audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            if (which) {
                func_0022F5D0(GetRiderSpeakerBit(rider));
                audio->SPEECH_SetRequest(1, &rider->Position, 0, 13, 0.0f);
            } else {
                audio->func_00235090(rider);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235468__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00235468(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 && (rider->Unknown41C == 1 || audio->GetFocusRider(-1) == rider) && audio->SPEECH_IsReady(1)) {
        int speaker = GetRiderSpeakerBit(rider);
        if (audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            func_0022F820(speaker);
            audio->SPEECH_SetRequest(1, &rider->Position, 0, rider->Unknown464->Unknown64, 0.0f);
        }
    }
}
#endif

void func_00235528()
{
}

INCLUDE_ASM("_Unknown/tu_002307F0", StoreScriptHandle__Fi);
#ifdef SKIP_ASM
// Queues the handle of a tutorial sentence.
void StoreScriptHandle(int handle)
{
    Push(gpBXAudio->Unknown7DD4, handle);
    gpBXAudio->func_00228BB0(1, 0);
    gpBXAudio->Unknown7DD8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", InitScriptSpeech__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::InitScriptSpeech()
{
    if (!Unknown6E64) {
        Unknown6E64 = 1;
        Unknown7DD4 = new ("CharScriptSampleHandles", 0x10) cCircBuffer(20);
        ClearAndPurge(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", PurgeScriptSpeech__8cBXAudio);
#ifdef SKIP_ASM
// Stops the speech and frees its queue.
void cBXAudio::PurgeScriptSpeech()
{
    if (Unknown6E64) {
        ClearAndPurge(1);
        Unknown6E64 = 0;
        delete Unknown7DD4;
        Unknown7DD4 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", QueueScriptLine__8cBXAudioi);
#ifdef SKIP_ASM
// Queues a line for no rider; the numbers below 1000 are sounds.
void cBXAudio::QueueScriptLine(int line)
{
    if (line < 1000) {
        return;
    }
    SayScriptLine(this, 0, line, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", IsScriptLineReady__8cBXAudio);
#ifdef SKIP_ASM
bool cBXAudio::IsScriptLineReady()
{
    if (!Unknown6E64) {
        return 1;
    }
    int handle = SPEECH_GetStreamHandle(1);
    if (!STREAM_Requests(handle)) {
        return 1;
    }
    return STREAM_IsBufferFilled(handle, 500);
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235778__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00235778(int)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", PlayScriptEvent__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// Plays what a rider says or does: below 128 a sound of bank 7, below 256 one of two music events, from 1000 on a line
// of speech. When there is a speech queue, the lines waiting in it are given the rider's position and started.
void cBXAudio::PlayScriptEvent(cBoarder* rider, int event)
{
    if (!Unknown7DD0) {
        return;
    }
    if (event < 1000) {
        if (event < 0x80) {
            SFX_Begin(7, event);
            OPTS_Viewport(GetClosestCamera(rider));
            OPTS_VolControl(GetCurrAppliedVolumePtr(3));
            OPTS_Radius(gRiderHearingRadius, -1.0f);
            OPTS_Position(&rider->Position);
            Unknown6E08 = SFX_End();
        } else if (event < 0x100) {
            int musicEvent = event - 0x80;
            if (musicEvent == 0x50) {
                func_0021D9B0(rider);
            } else if (musicEvent == 0x51) {
                func_0021D680(rider);
            }
        }
    } else if (!Unknown6E64) {
        SayScriptLine(this, rider, event, 0);
    } else if (Unknown7DD4->Head != Unknown7DD4->Tail) {
        int handle = Pop(Unknown7DD4);
        while (handle != -2) {
            if (handle >= 0) {
                BANKMONITOR_GetHandle(handle, MONITOR_STREAM)->mPosition = &rider->Position;
                STREAM_ReleaseHold(SPEECH_GetStreamHandle(1), handle);
            }
            handle = Pop(Unknown7DD4);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", StopAISpeech__8cBXAudio);
#ifdef SKIP_ASM
// Stops the rider's sound and the speech.
void cBXAudio::StopAISpeech()
{
    BANKMONITOR_StopHandle(Unknown6E08, 0.0f, MONITOR_BANK);
    ClearAndPurge(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", SayScriptLine__FP8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
// Starts a line of speech at a rider, or at the first one when the line is queued without a rider.
void SayScriptLine(cBXAudio* audio, cBoarder* rider, int line, int queue)
{
    if (line < 1000) {
        return;
    }
    func_0022FD00(line);
    t4vect* position = 0;
    if (rider) {
        position = &rider->Position;
    } else if (queue) {
        position = &cAppMan::TheAppMan->Unknown730->getRider(0)->Position;
    }
    if (queue) {
        audio->func_00228BB0(1, -1);
        audio->Unknown7DD8 = 0;
        audio->SPEECH_SetRequest(1, position, StoreScriptHandle, 0, 1500.0f);
        if (!audio->Unknown7DD8) {
            Push(audio->Unknown7DD4, -1);
        }
        Push(audio->Unknown7DD4, -2);
        audio->func_00228BB0(1, 0);
    } else {
        audio->SPEECH_SetRequest(1, position, 0, 0, 1500.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", ShouldSay__FP8cBXAudioi);
#ifdef SKIP_ASM
int ShouldSay(cBXAudio* audio, int kind)
{
    int level = audio->Unknown383C;
    if (audio->Unknown6E68 < level) {
        level = audio->Unknown6E68;
    }
    return static_cast<int>(BXrand() & 0x3FF) < D_003A3528[kind][level];
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", _GLOBAL_$I$GetSpeakerBit__Fi);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235E70__FP11cCircBufferi);
#ifdef SKIP_ASM
// The same code as cCircBuffer's destructor at 0x209B40.
void func_00235E70(cCircBuffer* buffer, int inCharge)
{
    if (buffer->Array) {
        delete[] buffer->Array;
    }
    if (inCharge & 1) {
        operator delete(buffer);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235EC8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_00235EC8(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235F08__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_00235F08(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

// The chance, out of 1024, of each kind at each level.
extern const int D_003A3528[24][10] = {
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0, 0, 0, 0, 0 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0, 0 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x200, 0x200, 0x200, 0, 0, 0, 0, 0 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0, 0, 0xFF, 0xFF, 0xFF, 0x200, 0x200, 0x200, 0x400, 0x400 },
    { 0x400, 0x400, 0x200, 0x200, 0x200, 0, 0, 0, 0, 0 },
    { 0x400, 0x400, 0x200, 0x200, 0x200, 0, 0, 0, 0, 0 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0, 0, 0, 0xFF, 0xFF, 0x200, 0x200, 0x200, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x200, 0x200, 0x200, 0, 0, 0, 0, 0 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
    { 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400, 0x400 },
};

// The points a trick needs for each kind of remark.
extern const int D_003A38E8[3] = {
    0, 0xFA0, 0x2710,
};

// The unit's .data, at the end of the file (doc/data_sections.md).
extern const char D_003A25F0[];

float gRiderHearingRadius = 30.0f;
const char* kpNarratorScriptFilename = D_003A25F0;
