#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "object/objunknown346488.h"
#include "ai/boardercache.h"
#include "main/memcard.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "sound/ssxSpeech.h"
#include "main/raceprogress.h"
#include "ai/ai.h"
#include "bx/bxutil.h"
#include "main/gamedata.h"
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
// Descriptive name: whether a rider dislikes another, or was made angry by them not long ago.
int IsAngryAt(cBXAudio* audio, cBoarder* rider, cBoarder* opponent);
#endif

#ifdef SKIP_ASM
// Descriptive name: the announcer's kinds of remarks, the rows of kLineChances. 19 to 22 are types of path events.
enum tRemarkKind {
    REMARK_TRICK_SMALL, REMARK_TRICK_GOOD, REMARK_TRICK_BIG, REMARK_SCORE_EVENT, REMARK_REPEATED_TRICK,
    REMARK_EVENT_START, REMARK_RANKING_CHANGE, REMARK_PUNCH, REMARK_WIPEOUT, REMARK_TURBO_USE,
    REMARK_TURBO_DENY, REMARK_CHECKPOINT, REMARK_TEN_SECONDS, REMARK_TIME_UP, REMARK_PATH_EVENT_19_OR_20,
    REMARK_PATH_EVENT_21, REMARK_SHOWOFF_REMARK, REMARK_RIDER_ANGRY, REMARK_PATH_EVENT_22, REMARK_UBER_START,
    REMARK_RIDER_COLLISION, REMARK_BIG_JUMP, REMARK_FINISH_LINE, REMARK_UBER_TRICK, NUM_REMARKS
};

// Descriptive name: The chance out of 1024 of each kind of line, for each of ten levels of talkativeness.
static const int kLineChances[NUM_REMARKS][10] = {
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

// Descriptive name: The points a trick needs for each kind of remark.
static const int kTrickRemarkPoints[3] = {
    0, 0xFA0, 0x2710,
};
#endif

INCLUDE_RODATA("sound/ssxSpeech", D_003A25C0);

INCLUDE_RODATA("sound/ssxSpeech", D_003A25D0);

float gRiderHearingRadius = 30.0f;
const char* kpNarratorScriptFilename = "data/config/nascript.inf";

INCLUDE_ASM("sound/ssxSpeech", GetSpeakerBit__Fi);
#ifdef SKIP_ASM
// Descriptive name: Returns the speech bit of a character.
int GetSpeakerBit(int value)
{
    switch (value) {
    case RIDER_EDDIE:
        return kSpeechRider_Eddie;
    case RIDER_KAORI:
        return kSpeechRider_Kaori;
    case RIDER_LUTHER:
        return kSpeechRider_Luther;
    case RIDER_MAC:
        return kSpeechRider_Mac;
    case RIDER_MOBY:
        return kSpeechRider_Moby;
    case RIDER_ZOE:
        return kSpeechRider_Zoe;
    case RIDER_JP:
        return kSpeechRider_JP;
    case RIDER_ELISE:
        return kSpeechRider_Elise;
    case RIDER_PSYMON:
        return kSpeechRider_Psymon;
    case RIDER_SEEIAH:
        return kSpeechRider_Seeiah;
    case RIDER_BRODI:
        return kSpeechRider_Brodi;
    case RIDER_MARISOL:
        return kSpeechRider_Marisol;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetRelationBit__Fi);
#ifdef SKIP_ASM
// Descriptive name: the bit of a rider (0 to 11) in the mask that the relation line takes.
int GetRelationBit(int value)
{
    switch (value) {
    case RIDER_EDDIE:
        return kSpeechRider_Eddie;
    case RIDER_KAORI:
        return kSpeechRider_Kaori;
    case RIDER_LUTHER:
        return kSpeechRider_Luther;
    case RIDER_MAC:
        return kSpeechRider_Mac;
    case RIDER_MOBY:
        return kSpeechRider_Moby;
    case RIDER_ZOE:
        return kSpeechRider_Zoe;
    case RIDER_JP:
        return kSpeechRider_JP;
    case RIDER_ELISE:
        return kSpeechRider_Elise;
    case RIDER_PSYMON:
        return kSpeechRider_Psymon;
    case RIDER_SEEIAH:
        return kSpeechRider_Seeiah;
    case RIDER_BRODI:
        return kSpeechRider_Brodi;
    case RIDER_MARISOL:
        return kSpeechRider_Marisol;
    default:
        return kSpeechRider_None;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetTrackBit__Fv);
#ifdef SKIP_ASM
// The current track as a speech parameter.
// Descriptive name: Returns the narrator's speech bit for the current track.
int GetTrackBit()
{
    switch (gGameData.Roster.Course) {
    case kVenueGaribaldi:
        return kSpeechTrack_Garibaldi;
    case kVenueSnowdream:
        return kSpeechTrack_Snowdream;
    case kVenueElysiumAlps:
        return kSpeechTrack_ElysiumAlps;
    case kVenueMesablanca:
        return kSpeechTrack_Mesablanca;
    case kVenueMerquryCity:
        return kSpeechTrack_MerquryCity;
    case kVenueTokyoMegaplex:
        return kSpeechTrack_TokyoMegaplex;
    case kVenueAlohaIceJam:
        return kSpeechTrack_AlohaIceJam;
    case kVenuePipedream:
        return kSpeechTrack_Pipedream;
    case kVenueUntracked:
        return kSpeechTrack_Untracked;
    case kVenueAlaska:
        return kSpeechTrack_Alaska;
    case kVenueBigAirDome:
    case kVenueTrickTutorial:
    default:
        return kSpeechTrack_Garibaldi;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", StoreNarratorHandle__Fi);
#ifdef SKIP_ASM
// Remembers the handle of the sentence that was queued.
// Descriptive name: Keeps the sample handle of the narrator line that was requested last.
void StoreNarratorHandle(int handle)
{
    gpBXAudio->LastNarratorHandle = handle;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetSpeechLanguageMask__FP8cBXAudio);
#ifdef SKIP_ASM
// The language as a speech parameter.
// Descriptive name: Returns the speech bit of the game's language.
int GetSpeechLanguageMask(cBXAudio* audio)
{
    switch (cAppMan::TheAppMan->Language) {
    case kLanguageAmerican:
    case kLanguageBritish:
        return kSpeechLanguage_English;
    case kLanguageJapanese:
        return kSpeechLanguage_Japanese;
    case kLanguageGerman:
        return kSpeechLanguage_German;
    case kLanguageFrench:
        return kSpeechLanguage_French;
    default:
        return kSpeechLanguage_English;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", LoadNarratorBreakpoints__8cBXAudioPCc);
#ifdef SKIP_ASM
// Reads the narrator's lines from its script: the section `name`, then the one of the language.
void cBXAudio::LoadNarratorBreakpoints(const char* name)
{
    NarratorHandles = new ("NarrSpeechBreakpoints", 0) cCircBuffer(10);
    NarratorSentences = new ("NarrSpeechSamples", 0) tSpokenSequence[15];
    NumNarratorSentences = 0;
    MEM_clear(NarratorSentences, 15 * sizeof(tSpokenSequence));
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
            sprintf(localName, "%s%s", name, suffixes[cAppMan::TheAppMan->Language]);
            section = localName;
            break;
        }
        if (parser.FindSection(section)) {
            while (!parser.IsEOF()) {
                tSpokenSequence* line = &NarratorSentences[NumNarratorSentences++];
                int count = 0;
                char* id = parser.GetName();
                sscanf(id, "%d", &line->Id);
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
                            line->Sentences[count] = -1;
                        } else {
                            token[used] = 0;
                            sscanf(token, "%d", &line->Sentences[count]);
                        }
                        count++;
                        used = 0;
                    } else {
                        token[used++] = value[i];
                    }
                }
                line->Sentences[count] = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", FreeNarratorBreakpoints__FP8cBXAudio);
#ifdef SKIP_ASM
// Descriptive name: Frees the breakpoints of the narrator's sentences.
void FreeNarratorBreakpoints(cBXAudio* audio)
{
    if (audio->NarratorHandles) {
        delete audio->NarratorHandles;
        audio->NarratorHandles = 0;
    }
    if (audio->NarratorSentences) {
        delete[] audio->NarratorSentences;
        audio->NarratorSentences = 0;
    }
    audio->NumNarratorSentences = 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", AddNarratorLine__FP8cBXAudioi);
#ifdef SKIP_ASM
// Speaks a numbered sentence: each thousand is another kind.
// Descriptive name: Sends the narrator event for a line number and requests its speech.
void AddNarratorLine(cBXAudio* audio, int line)
{
    if (line >= 1000) {
        const int language = GetSpeechLanguageMask(audio);
        if (line < 2000) {
            addNarratorLine1000Event(line - 1000, language);
        } else if (line < 3000) {
            addNarratorLine2000Event(line - 2000, language);
        } else if (line < 4000) {
            addNarratorLine3000Event(line - 3000, language);
        } else if (line < 5000) {
            addNarratorLine4000Event(line - 4000, language);
        } else if (line < 6000) {
            int which = 1 << (line - 5001);
            addNarratorLine5000Event(which);
        } else if (line < 7000) {
            addNarratorLine6000Event(line - 6000, language);
        }
        audio->SPEECH_SetRequest(SPEECH_NARRATOR, 0, StoreNarratorHandle, 1, 0.0f);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayNarratorLines__FP8cBXAudioi);
#ifdef SKIP_ASM
// Speaks the sentences of line id.
// Descriptive name: Requests the narrator lines listed under this id.
void PlayNarratorLines(cBXAudio* audio, int id)
{
    tSpokenSequence* line = 0;
    for (int i = 0; i < audio->NumNarratorSentences; i++) {
        if (audio->NarratorSentences[i].Id == id) {
            line = &audio->NarratorSentences[i];
        }
    }
    if (line) {
        audio->LastNarratorHandle = -1;
        int sentence;
        for (int i = 0; (sentence = line->Sentences[i]) != 0; i++) {
            if (sentence == -1) {
                Push(audio->NarratorHandles, audio->LastNarratorHandle);
            } else {
                AddNarratorLine(audio, sentence);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PopPlayedNarratorLines__FP8cBXAudio);
#ifdef SKIP_ASM
// Drops the queued handles that are finished and returns how many, or 1 when none was queued.
// Descriptive name: Removes the narrator lines that have been played from the queue and returns how many there were.
int PopPlayedNarratorLines(cBXAudio* audio)
{
    if (!audio->NarratorHandles || Empty(audio->NarratorHandles)) {
        return 1;
    }
    int count = 0;
    while ((!Empty(audio->NarratorHandles) &&
    audio->STREAM_IsRequestedDequeued(audio->NarratorHandles->Array[audio->NarratorHandles->Tail])) ||
           Peek(audio->NarratorHandles) < 0) {
        Pop(audio->NarratorHandles);
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayRelations__FP8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// Tells whom a rider likes or dislikes, or that there is nobody.
// Descriptive name: has the announcer tell whom a rider likes or dislikes, or that there is nobody.
void SayRelations(cBXAudio* audio, cBoarder* rider, int kind)
{
    if (gGameData.Roster.Mode == kGameModeCircuitRace && gGameData.getHeat() == kHeat_QuarterFinal) {
        int track = GetTrackBit() | 0x400;
        const int speaker = GetSpeakerBit(rider->Entry->Speaker);
        const int language = GetSpeechLanguageMask(audio);
        int others = 0;
        switch (kind) {
        case kSayRelations_None:
            others = kSpeechRider_None;
            break;
        case kSayRelations_Rivals:
            for (int i = 0; i < RIDER_COUNT; i++) {
                if (gpAggressionManager->getRelation(rider->Entry->Rider, i) == RELATION_RIVAL) {
                    others |= GetRelationBit(i);
                }
            }
            break;
        case kSayRelations_Friends:
            for (int i = 0; i < RIDER_COUNT; i++) {
                if (gpAggressionManager->getRelation(rider->Entry->Rider, i) == RELATION_FRIEND) {
                    others |= GetRelationBit(i);
                }
            }
            break;
        }
        addRelationsEvent(track, others, speaker, language);
        audio->SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 1, 0.0f);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsNarratorPlaying__FP8cBXAudio);
#ifdef SKIP_ASM
// Descriptive name: Tells whether the narrator is speaking.
int IsNarratorPlaying(cBXAudio* audio)
{
    int handle = audio->STREAM_GetCurrActiveSampleHandle(audio->SPEECH_GetStreamHandle(SPEECH_NARRATOR));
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

INCLUDE_ASM("sound/ssxSpeech", StopNarrator__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopNarrator()
{
    int handle = STREAM_GetCurrActiveSampleHandle(SPEECH_GetStreamHandle(SPEECH_NARRATOR));
    if (handle >= 0) {
        cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle, static_cast<eMonitorType>(3));
        if (instance && reinterpret_cast<int>(instance->mPtr) == 1) {
            ClearAndPurge(SPEECH_NARRATOR);
            if (NarratorHandles) {
                NarratorHandles->Tail = NarratorHandles->Head;
            }
        }
    }
}
#endif

INCLUDE_RODATA("sound/ssxSpeech", D_003A26E8);

INCLUDE_RODATA("sound/ssxSpeech", D_003A26F0);

INCLUDE_RODATA("sound/ssxSpeech", D_003A26F8);

INCLUDE_RODATA("sound/ssxSpeech", D_003A2700);

INCLUDE_RODATA("sound/ssxSpeech", D_003A2708);

INCLUDE_RODATA("sound/ssxSpeech", D_003A2720);

INCLUDE_ASM("sound/ssxSpeech", SayLessonLine__8cBXAudioi);
#ifdef SKIP_ASM
// 92.5%, see doc/problematic_functions.md
void cBXAudio::SayLessonLine(int value)
{
    if (!ReplayMode()) {
        int event = 0;
        switch (value) {
        case 0:
            if (!(LinesSaid & LINE_SAID_LESSON_0)) {
                LinesSaid |= LINE_SAID_LESSON_0;
                event |= 1;
            }
            break;
        case 1:
            if (!(LinesSaid & LINE_SAID_LESSON_1)) {
                LinesSaid |= LINE_SAID_LESSON_1;
                event |= 2;
            }
            break;
        case 2:
            if (!(LinesSaid & LINE_SAID_LESSON_2)) {
                LinesSaid |= LINE_SAID_LESSON_2;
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
        addLessonLineEvent(event, GetSpeechLanguageMask(this), 1);
        SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayPointDistribution__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SayPointDistribution(int index)
{
    int which = kPointDistributionBits[index];
    addPointDistributionEvent(which, GetSpeechLanguageMask(this));
    SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
}
#endif

// Which entry each index takes.
extern const int kPointDistributionBits[10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200,
};

INCLUDE_RODATA("sound/ssxSpeech", D_003A2778);

INCLUDE_ASM("sound/ssxSpeech", SayEventResult__FP8cBXAudio);
#ifdef SKIP_ASM
// Introduces the riders once, before a race or a show-off.
int SayEventResult(cBXAudio* audio)
{
    if (audio->LinesSaid & LINE_SAID_RESULT) {
        return 0;
    }
    if (audio->ReplayMode()) {
        return 0;
    }
    switch (gGameData.Roster.Mode) {
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        return SayRaceResult(audio);
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        return SayShowoffResult(audio);
    case kGameModeLesson:
    case kGameModePracticeTimedRace:
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetResultBits__FP8cBXAudioi);
#ifdef SKIP_ASM
// What is worth saying about the results of the rider with character id.
int GetResultBits(cBXAudio* audio, int id)
{
    int result = 0;
    tRaceRoster* roster = gGameData.getRoster();
    tRaceResults* results = &gGameData.Results;
    for (int i = 0; i < roster->Count; i++) {
        if (roster->Entries[i].SlotId == id) {
            tRiderResult* rider = &results->Records[i];
            int low = 0;
            int high = 0;
            int first = 0;
            int second = 0;
            if (roster->Course == kVenueGaribaldi) {
                low = 30000;
                high = 90000;
                first = 5;
                second = 10;
            }
            if (roster->Course == kVenueSnowdream) {
                low = 25000;
                high = 75000;
                first = 4;
                second = 8;
            }
            if (roster->Course == kVenueMesablanca) {
                low = 27000;
                high = 81000;
                first = 4;
                second = 9;
            }
            if (roster->Course == kVenueAlaska) {
                low = 34500;
                high = 103500;
                first = 5;
                second = 11;
            }
            if (roster->Course == kVenuePipedream) {
                low = 7715;
                high = 23145;
                first = 1;
                second = 2;
            }
            if (roster->Course == kVenueTokyoMegaplex) {
                low = 32000;
                high = 96000;
                first = 5;
                second = 10;
            }
            if (roster->Course == kVenueElysiumAlps) {
                low = 38500;
                high = 115500;
                first = 6;
                second = 12;
            }
            if (roster->Course == kVenueAlohaIceJam) {
                low = 21000;
                high = 63000;
                first = 3;
                second = 7;
            }
            if (roster->Course == kVenueBigAirDome) {
                low = 7715;
                high = 23145;
                first = 1;
                second = 2;
            }
            if (roster->Course == kVenueMerquryCity) {
                low = 32000;
                high = 96000;
                first = 5;
                second = 10;
            }
            if (roster->Course == kVenueUntracked) {
                low = 7715;
                high = 23145;
                first = 1;
                second = 2;
            }
            if (rider->SumTick <= low) {
                result |= 0x10C;
            }
            if (rider->SumTick >= high) {
                result |= 0x230;
            }
            if (rider->NumResets >= first) {
                result |= 0x240;
            }
            if (rider->NumWipeouts >= second) {
                result |= 0x280;
            }
            if (rider->NumFrags == 0) {
                result |= 0x101;
            }
            if (rider->NumFrags >= 2) {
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

INCLUDE_ASM("sound/ssxSpeech", SayRaceResult__FP8cBXAudio);
#ifdef SKIP_ASM
// Introduces the first player's rider and its place.
int SayRaceResult(cBXAudio* audio)
{
    if (audio->LinesSaid & LINE_SAID_RESULT) {
        return 0;
    }
    if (audio->ReplayMode()) {
        return 0;
    }
    int place = -1;
    int id = -1;
    tRaceRoster* roster = gGameData.getRoster();
    tRaceResults* results = &gGameData.Results;
    for (int i = 0; i < roster->Count; i++) {
        int current = roster->Entries[results->Order[i]].SlotId;
        if (current >= 0) {
            place = i;
            id = current;
            break;
        }
    }
    int position = 0;
    if (place != 0 && place == roster->Count - 1) {
        position = kSpeechPlace_Last;
    } else {
        switch (place) {
        case 0:
            position = kSpeechPlace_First;
            break;
        case 1:
            position = kSpeechPlace_Second;
            break;
        case 2:
            position = kSpeechPlace_Third;
            break;
        case 3:
            position = kSpeechPlace_Fourth;
            break;
        case 4:
            position = kSpeechPlace_Fifth;
            break;
        }
    }
    int known = 1;
    tHiScoreRecord* records = gBeatenRecords;
    for (int i = 0; records[i].Rider >= 0; i++) {
        if (records[i].Rider == id) {
            known = 2;
            break;
        }
    }
    known |= 4;
    const int language = GetSpeechLanguageMask(audio);
    const int record = GetResultBits(audio, id);
    addRaceResultEvent(position, known, language, record, 1);
    if (gGameData.Roster.Mode == kGameModeCircuitRace && gGameData.getHeat() == kHeat_Final) {
        int medal = 0;
        switch (place) {
        case 0:
            medal = kSpeechMedal_Gold;
            break;
        case 1:
            medal = kSpeechMedal_Silver;
            break;
        case 2:
            medal = kSpeechMedal_Bronze;
            break;
        default:
            medal = kSpeechMedal_None;
            break;
        }
        addRaceMedalEvent(medal, 2, language, record, 1);
    }
    audio->SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
    audio->LinesSaid |= LINE_SAID_RESULT;
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayShowoffResult__FP8cBXAudio);
#ifdef SKIP_ASM

int SayShowoffResult(cBXAudio* audio)
{
    if (audio->LinesSaid & LINE_SAID_RESULT) {
        return 0;
    }
    if (audio->ReplayMode()) {
        return 0;
    }
    tRaceRoster* roster = gGameData.getRoster();
    if (roster->Count >= 2) {
        return 0;
    }
    int id = roster->Entries[0].SlotId;
    int place = getShowoffMedal(gGameData.Results.Records[0].TotalPoints, roster->Course);
    int medal = 0;
    switch (place) {
    case kMedalGold:
        medal = kSpeechMedal_Gold;
        break;
    case kMedalSilver:
        medal = kSpeechMedal_Silver;
        break;
    case kMedalBronze:
        medal = kSpeechMedal_Bronze;
        break;
    default:
        medal = kSpeechMedal_None;
        break;
    }
    const int language = GetSpeechLanguageMask(audio);
    int record = GetResultBits(audio, id) & 0x3C0;
    audio->ClearAndPurge(SPEECH_NARRATOR);
    addShowoffResultEvent(medal, 3, language, record, 0x11, 1);
    audio->SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
    audio->LinesSaid |= LINE_SAID_RESULT;
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayResultsScreen__8cBXAudio);
#ifdef SKIP_ASM
// Sums up the race once it is over.
void cBXAudio::SayResultsScreen()
{
    if (LinesSaid & LINE_SAID_RESULTS_SCREEN) {
        return;
    }
    LinesSaid |= LINE_SAID_RESULTS_SCREEN;
    if (SayEventResult(this)) {
        addNarratorLine5000Event(2);
        SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
    }
    cGameData* table = &gGameData;
    const int language = GetSpeechLanguageMask(this);
    int kind = 2;
    tRaceRoster* roster = table->getRoster();
    tRaceResults* results = &table->Results;
    if (roster->Mode == kGameModeCircuitRace) {
        int id = -1;
        int found = 0;
        for (int i = 0; i < gGameData.Roster.Count; i++) {
            int current = gGameData.getRoster()->Entries[results->Order[i]].SlotId;
            if (current >= 0) {
                if (id <= -1) {
                    id = current;
                }
                if (i < gGameData.Roster.Count / 2) {
                    found = 1;
                    break;
                }
            }
        }
        if (found) {
            int heat = gGameData.getHeat();
            int next = 1;
            switch (heat) {
            case kHeat_QuarterFinal:
                next = 3;
                break;
            case kHeat_SemiFinal:
                next = 9;
                break;
            case kHeat_Final:
                next = 4;
                break;
            }
            addResultsLineEvent(0xB, next, language, kind);
            SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
            int best = 0;
            int player = 0;
            for (int i = 0; i < gGameData.Roster.Count; i++) {
                int other = gGameData.getRoster()->Entries[i].SlotId;
                if (other >= 0) {
                    player += other < id;
                }
            }
            int count = gGameData.Roster.Count / 2;
            if (heat == kHeat_Final) {
                count = gGameData.Roster.Count;
            }
            int most = 2;
            for (int i = 0; i < count; i++) {
                int entry = results->Order[i];
                int value = results->Records[entry].AttackPoints[player];
                if (value >= most) {
                    most = value;
                    best = GetSpeakerBit(gGameData.Roster.Entries[entry].Rider);
                }
            }
            if (best) {
                if (!SPEECH_IsReady(SPEECH_NARRATOR)) {
                    addNarratorLine5000Event(2);
                    SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
                }
                addTopAttackerEvent(best, language);
                SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
            }
        }
    } else if (roster->Mode == kGameModeCircuitShowoff) {
        // The match needs the named result (98.3% with the call in the test).
        bool medal = getShowoffMedal(results->Records[0].TotalPoints, roster->Course) != kMedalNone;
        if (medal) {
            addResultsLineEvent(0x11, 4, language, kind);
            SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
        }
    }
    SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayNextRace__8cBXAudio);
#ifdef SKIP_ASM
// Tells the crowd's favour before the race: how many of the others are angry with the first player's rider, and how many
// are not.
// 97.3%, see doc/problematic_functions.md
void cBXAudio::SayNextRace()
{
    SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
    tRaceRoster* roster = gGameData.getRoster();
    if ((roster->Mode == kGameModeCircuitRace || roster->Mode == kGameModePracticeRace) &&
        gGameData.countPlayers() < 2) {
        if (!SPEECH_IsReady(SPEECH_NARRATOR)) {
            addNarratorLine5000Event(2);
            SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
        }
        const int language = GetSpeechLanguageMask(this);
        int id = static_cast<signed char>(*gGameData.getSlotIdPointer(0));
        int entry = -1;
        for (int i = 0; i < roster->Count; i++) {
            if (roster->Entries[i].SlotId == id) {
                entry = i;
                break;
            }
        }
        int angryRiders = 0;
        int calmRiders = 0;
        for (int i = 0; i < roster->Count; i++) {
            if (roster->Entries[i].SlotId == -1) {
                const tOpinion& opinion = roster->Entries[i].Opinions[entry];
                float anger = opinion.Anger;
                if (anger > 80.0f) {
                    angryRiders++;
                } else if (anger <= 20.0f) {
                    calmRiders++;
                }
            }
        }
        int mood = 0;
        if (angryRiders >= 2) {
            if (calmRiders >= 2) {
                mood = kSpeechMood_Divided;
            }
            mood |= kSpeechMood_ManyAngry;
        } else if (angryRiders == 0) {
            mood = kSpeechMood_NoneAngry;
        }
        if (calmRiders >= 2) {
            mood |= kSpeechMood_ManyCalm;
        } else if (calmRiders == 0) {
            mood |= kSpeechMood_NoneCalm;
        }
        addOpponentMoodEvent(mood, language);
        SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayNewRecord__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SayNewRecord(int place)
{
    if (!SayEventResult(this)) {
        const int language = GetSpeechLanguageMask(this);
        int event = 1;
        int which = 1;
        switch (gGameData.Roster.Mode) {
        case kGameModePracticeShowoff:
        case kGameModeCircuitShowoff:
            event |= 0x10;
            if (place < 10) {
                which = 5;
            }
            break;
        case kGameModeCircuitRace:
            event |= 2;
        case kGameModePracticeRace:
            event |= 8;
            if (place < 5) {
                which = 3;
            }
            break;
        case kGameModeLesson:
        case kGameModePracticeTimedRace:
            break;
        }
        addNewRecordEvent(event, which, language);
        SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayUnlocked__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayUnlocked()
{
    if (SayEventResult(this)) {
        addNarratorLine5000Event(2);
        SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
    }
    const int language = GetSpeechLanguageMask(this);
    int count = gNumPrizes;
    const tPrize* entries = gPrizes;
    for (int i = 0; i < count; i++) {
        if (entries[i].Kind < 0) {
            continue;
        }
        if (entries[i].Kind < PRIZE_KIND_CHARACTER) {
            int track = 0;
            switch (entries[i].Index) {
            case kVenueGaribaldi:
                track = kSpeechTrack_Garibaldi;
                break;
            case kVenueSnowdream:
                track = kSpeechTrack_Snowdream;
                break;
            case kVenueElysiumAlps:
                track = kSpeechTrack_ElysiumAlps;
                break;
            case kVenueMesablanca:
                track = kSpeechTrack_Mesablanca;
                break;
            case kVenueMerquryCity:
                track = kSpeechTrack_MerquryCity;
                break;
            case kVenueAlohaIceJam:
                track = kSpeechTrack_AlohaIceJam;
                break;
            case kVenuePipedream:
                track = kSpeechTrack_Pipedream;
                break;
            case kVenueUntracked:
                track = kSpeechTrack_Untracked;
                break;
            case kVenueTokyoMegaplex:
                track = kSpeechTrack_TokyoMegaplex;
                break;
            case kVenueAlaska:
                track = kSpeechTrack_Alaska;
                break;
            }
            addTrackUnlockedEvent(track, language);
        }
    }
    SPEECH_SetRequest(SPEECH_NARRATOR, 0, 0, 0, 0.0f);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayTrick__8cBXAudioP8cBoarderPC13tTrickNameDefi);
#ifdef SKIP_ASM
// Announces a trick, and describes it when NumTrickNamesSaid is still 0. The original assigns specialLine again at the end
// without using it: the second name is never spoken, but its jump table is in the game.
// 98.4%, see doc/problematic_functions.md
void cBXAudio::SayTrick(cBoarder* rider, const tTrickNameDef* trick, int points)
{
    if (!ReplayMode() && TrickSpeechAccepted && rider->FinishTime < 0) {
        int kind = 2;
        while (kind >= 0 && points < kTrickRemarkPoints[kind]) {
            kind--;
        }
        if (ShouldSay(this, kind)) {
            addTrickRemarkEvent(4, 2, 2, points < 4000 ? 1 : 2);
            if (NumTrickNamesSaid == 0) {
                int sideBits = 0;
                int spinBit = 0;
                int railBit = 0;
                int flipBit = 0;
                int offAxisFlipBit = 0;
                int flipCountBit = 0;
                int grabLine = -1;
                int specialLine = -1;
                switch (trick->takeoff) {
                case kTakeoff_None:
                    railBit = 2;
                    break;
                case kTakeoff_Switch:
                    railBit = 2;
                    break;
                case kTakeoff_RailTo:
                    railBit = 1;
                    break;
                case kTakeoff_RailToSwitch:
                    railBit = 1;
                    break;
                }
                if (trick->railSpin || trick->rail || trick->spin || trick->flip ||
                    trick->special || trick->grab) {
                    switch (trick->orient) {
                    case kOrient_None:
                        break;
                    case kOrient_FS:
                        sideBits = 1;
                        break;
                    case kOrient_BS:
                        sideBits = 2;
                        break;
                    }
                    switch (trick->rail) {
                    case kRail_None:
                        railBit = 2;
                        break;
                    case kRail_5050:
                        railBit = 4;
                        sideBits |= 4;
                        break;
                    case kRail_Switch5050:
                        railBit = 1;
                        sideBits |= 4;
                        break;
                    case kRail_BS:
                        railBit = 1;
                        sideBits |= 4;
                        break;
                    case kRail_FS:
                        railBit = 1;
                        sideBits |= 4;
                        break;
                    }
                    switch (trick->spin) {
                    case 0:
                        spinBit = 0x1;
                        break;
                    case 1:
                        spinBit = 0x2;
                        break;
                    case 2:
                        spinBit = 0x4;
                        break;
                    case 3:
                        spinBit = 0x8;
                        break;
                    case 4:
                        spinBit = 0x10;
                        break;
                    case 5:
                        spinBit = 0x20;
                        break;
                    case 6:
                        spinBit = 0x40;
                        break;
                    case 7:
                        spinBit = 0x80;
                        break;
                    case 8:
                        spinBit = 0x100;
                        break;
                    case 9:
                        spinBit = 0x200;
                        break;
                    case 10:
                        spinBit = 0x400;
                        break;
                    }
                    switch (trick->reps) {
                    case 0:
                        flipCountBit = 1;
                        break;
                    case 1:
                        flipCountBit = 2;
                        break;
                    case 2:
                        flipCountBit = 4;
                        break;
                    case 3:
                        flipCountBit = 8;
                        break;
                    }
                    switch (trick->flip) {
                    case kFlip_None:
                        break;
                    case kFlip_Front:
                        flipBit = 1;
                        break;
                    case kFlip_Back:
                        flipBit = 2;
                        break;
                    case kFlip_Rodeo:
                        offAxisFlipBit = 1;
                        break;
                    case kFlip_Misty:
                        offAxisFlipBit = 2;
                        break;
                    }
                    switch (trick->grab) {
                    case kGrab_None:
                        break;
                    case kGrab_Combo:
                        grabLine = 0x1E;
                        break;
                    case kGrab_CanadianBacon:
                        grabLine = 0xF;
                        break;
                    case kGrab_ChickenSalad:
                        grabLine = 0x15;
                        break;
                    case kGrab_Crail:
                        grabLine = 0x10;
                        break;
                    case kGrab_Cross:
                        grabLine = 0x2C;
                        break;
                    case kGrab_Experimental:
                        grabLine = 0x19;
                        break;
                    case kGrab_FlyingSquirrel:
                        grabLine = 0x7;
                        break;
                    case kGrab_Iguana:
                        grabLine = 0x11;
                        break;
                    case kGrab_Indy:
                        grabLine = 0x4;
                        break;
                    case kGrab_Japan:
                        grabLine = 0xA;
                        break;
                    case kGrab_Lein:
                        grabLine = 0x12;
                        break;
                    case kGrab_Melancholy:
                        grabLine = 0x13;
                        break;
                    case kGrab_Method:
                        grabLine = 0x5;
                        break;
                    case kGrab_Mute:
                        grabLine = 0x3;
                        break;
                    case kGrab_Nosegrab:
                        grabLine = 0x1;
                        break;
                    case kGrab_Nuclear:
                        grabLine = 0x16;
                        break;
                    case kGrab_RoastBeef:
                        grabLine = 0x17;
                        break;
                    case kGrab_Rocket:
                        grabLine = 0xB;
                        break;
                    case kGrab_Seatbelt:
                        grabLine = 0x9;
                        break;
                    case kGrab_Skunk:
                        grabLine = 0x68;
                        break;
                    case kGrab_Slob:
                        grabLine = 0xC;
                        break;
                    case kGrab_Spaghetti:
                        grabLine = 0x18;
                        break;
                    case kGrab_Stiffy:
                        grabLine = 0x8;
                        break;
                    case kGrab_Stalefish:
                        grabLine = 0x6;
                        break;
                    case kGrab_Stalemaskey:
                        grabLine = 0x14;
                        break;
                    case kGrab_SwissCheese:
                        grabLine = 0xE;
                        break;
                    case kGrab_Tailgrab:
                        grabLine = 0x2;
                        break;
                    case kGrab_CanadianBackBacon:
                        grabLine = 0x6F;
                        break;
                    case kGrab_RubberChickenSalad:
                        grabLine = 0x70;
                        break;
                    case kGrab_HolyCrail:
                        grabLine = 0x23;
                        break;
                    case kGrab_CrossTheRoad:
                        grabLine = 0x71;
                        break;
                    case kGrab_UnethicalExperimental:
                        grabLine = 0x72;
                        break;
                    case kGrab_SkinnedFlyingSquirrel:
                        grabLine = 0x73;
                        break;
                    case kGrab_IguanaKabob:
                        grabLine = 0x74;
                        break;
                    case kGrab_SinfulIndy:
                        grabLine = 0x75;
                        break;
                    case kGrab_MadeInJapan:
                        grabLine = 0x76;
                        break;
                    case kGrab_MeanLein:
                        grabLine = 0x77;
                        break;
                    case kGrab_GleefulMelancholy:
                        grabLine = 0x78;
                        break;
                    case kGrab_MethodMadness:
                        grabLine = 0x79;
                        break;
                    case kGrab_Mutation:
                        grabLine = 0x7A;
                        break;
                    case kGrab_Nosebleed:
                        grabLine = 0x7B;
                        break;
                    case kGrab_NuclearReactor:
                        grabLine = 0x7C;
                        break;
                    case kGrab_RoastBeefJerky:
                        grabLine = 0x7D;
                        break;
                    case kGrab_RocketBooster:
                        grabLine = 0x7E;
                        break;
                    case kGrab_BuckledSeatbelt:
                        grabLine = 0x7F;
                        break;
                    case kGrab_FunkySkunk:
                        grabLine = 0x80;
                        break;
                    case kGrab_TotalSlob:
                        grabLine = 0x81;
                        break;
                    case kGrab_MeatballedSpaghetti:
                        grabLine = 0x82;
                        break;
                    case kGrab_IffyStiffy:
                        grabLine = 0x83;
                        break;
                    case kGrab_FiletOStalefish:
                        grabLine = 0x84;
                        break;
                    case kGrab_FreshStalemaskey:
                        grabLine = 0x85;
                        break;
                    case kGrab_RipeSwissCheese:
                        grabLine = 0x86;
                        break;
                    case kGrab_TailWag:
                        grabLine = 0x87;
                        break;
                    case kGrab_CanCan:
                        grabLine = 0x88;
                        break;
                    case kGrab_HeelClicker:
                        grabLine = 0x89;
                        break;
                    case kGrab_CliffHanger:
                        grabLine = 0x8A;
                        break;
                    case kGrab_SuperMan:
                        grabLine = 0x8B;
                        break;
                    case kGrab_SadSack:
                        grabLine = 0x8C;
                        break;
                    case kGrab_HandInHand:
                        grabLine = 0x8D;
                        break;
                    case kGrab_PaddleWheel:
                        grabLine = 0x8E;
                        break;
                    case kGrab_Scooter:
                        grabLine = 0x8F;
                        break;
                    case kGrab_GutBuster:
                        grabLine = 0x90;
                        break;
                    case kGrab_Magician:
                        grabLine = 0x91;
                        break;
                    case kGrab_ProperPropeller:
                        grabLine = 0x92;
                        break;
                    case kGrab_BodyBoard:
                        grabLine = 0x93;
                        break;
                    case kGrab_NacNac:
                        grabLine = 0x94;
                        break;
                    case kGrab_Indian:
                        grabLine = 0x95;
                        break;
                    case kGrab_BarHop:
                        grabLine = 0x96;
                        break;
                    case kGrab_Nothing:
                        grabLine = 0x97;
                        break;
                    case kGrab_Blender:
                        grabLine = 0x98;
                        break;
                    case kGrab_Judo:
                        grabLine = 0x99;
                        break;
                    case kGrab_Footloose:
                        grabLine = 0x9A;
                        break;
                    case kGrab_Benihana:
                        grabLine = 0x9B;
                        break;
                    case kGrab_TheRake:
                        grabLine = 0x9C;
                        break;
                    case kGrab_FrogHop:
                        grabLine = 0x9D;
                        break;
                    case kGrab_Torpedo:
                        grabLine = 0x9E;
                        break;
                    case kGrab_NearMiss:
                        grabLine = 0x9F;
                        break;
                    case kGrab_Cordova:
                        grabLine = 0xA0;
                        break;
                    case kGrab_HartAttack:
                        grabLine = 0xA1;
                        break;
                    case kGrab_Mulisha:
                        grabLine = 0xA2;
                        break;
                    case kGrab_LazyBoy:
                        grabLine = 0xA3;
                        break;
                    case kGrab_Madonna:
                        grabLine = 0xA4;
                        break;
                    case kGrab_Airwalk:
                        grabLine = 0xA5;
                        break;
                    case kGrab_IronCross:
                        grabLine = 0xA6;
                        break;
                    case kGrab_Dervish:
                        grabLine = 0xA7;
                        break;
                    case kGrab_TripleH:
                        grabLine = 0xA8;
                        break;
                    case kGrab_FloorBoard:
                        grabLine = 0xA9;
                        break;
                    case kGrab_CoffinRoll:
                        grabLine = 0xAA;
                        break;
                    case kGrab_StuntMan:
                        grabLine = 0xAB;
                        break;
                    case kGrab_Worm:
                        grabLine = 0xAC;
                        break;
                    case kGrab_PirouetteGrind:
                        grabLine = 0xAD;
                        break;
                    case kGrab_BroncoBuster:
                        grabLine = 0xAE;
                        break;
                    case kGrab_WalkingTheDog:
                        grabLine = 0xAF;
                        break;
                    case kGrab_SuperManBarspin:
                        grabLine = 0xB0;
                        break;
                    case kGrab_PommelMe:
                        grabLine = 0xB1;
                        break;
                    case kGrab_HeadSpin2Poseur:
                        grabLine = 0xB2;
                        break;
                    case kGrab_LaLaLaLockStep:
                        grabLine = 0xB3;
                        break;
                    case kGrab_Guillotine:
                        grabLine = 0xB4;
                        break;
                    case kGrab_SoulGrind:
                        grabLine = 0xB5;
                        break;
                    case kGrab_Hang10Backflip:
                        grabLine = 0xB6;
                        break;
                    case kGrab_AerialSpock540:
                        grabLine = 0xB7;
                        break;
                    }
                    switch (trick->special) {
                    case kSpecial_Crippler:
                        specialLine = 0x67;
                        break;
                    case kSpecial_EggFlip:
                        specialLine = 0x69;
                        break;
                    case kSpecial_McTwist:
                        specialLine = 0x6A;
                        break;
                    case kSpecial_HaakonFlip:
                        specialLine = 0x6B;
                        break;
                    case kSpecial_Wetcat:
                        specialLine = 0x6C;
                        break;
                    case kSpecial_FullOn:
                        specialLine = 0x48;
                        break;
                    case kSpecial_Breakdancer:
                        specialLine = 0x44;
                        break;
                    case kSpecial_ScratchArtist:
                        specialLine = 0x45;
                        break;
                    case kSpecial_Famous:
                        specialLine = 0x3A;
                        break;
                    case kSpecial_DJ:
                        specialLine = 0x46;
                        break;
                    case kSpecial_Mindless:
                        specialLine = 0x49;
                        break;
                    case kSpecial_Banzai:
                        specialLine = 0x24;
                        break;
                    case kSpecial_Shiny:
                        specialLine = 0x3B;
                        break;
                    case kSpecial_Torpedo:
                        specialLine = 0x25;
                        break;
                    case kSpecial_Twister:
                        specialLine = 0x34;
                        break;
                    case kSpecial_NosePicker:
                        specialLine = 0x26;
                        break;
                    case kSpecial_Horrifying:
                        specialLine = 0x28;
                        break;
                    case kSpecial_Gross:
                        specialLine = 0x3C;
                        break;
                    case kSpecial_Backwash:
                        specialLine = 0x2F;
                        break;
                    case kSpecial_AmbulanceTrip:
                        specialLine = 0x41;
                        break;
                    case kSpecial_Ligament:
                        specialLine = 0x35;
                        break;
                    case kSpecial_Cartilage:
                        specialLine = 0x36;
                        break;
                    case kSpecial_Hospitalized:
                        specialLine = 0x42;
                        break;
                    case kSpecial_LifeInsurance:
                        specialLine = 0x40;
                        break;
                    case kSpecial_TrippedOut:
                        specialLine = 0x47;
                        break;
                    case kSpecial_PlainBrownWrapper:
                        specialLine = 0x4E;
                        break;
                    case kSpecial_BrownBag:
                        specialLine = 0x4D;
                        break;
                    case kSpecial_LunchBox:
                        specialLine = 0x4C;
                        break;
                    case kSpecial_GrabBag:
                        specialLine = 0x4B;
                        break;
                    case kSpecial_CrippledSquirrel:
                        specialLine = 0x2A;
                        break;
                    case kSpecial_Montezuma:
                        specialLine = 0x27;
                        break;
                    case kSpecial_Homesick:
                        specialLine = 0x4F;
                        break;
                    case kSpecial_DoubleJointed:
                        specialLine = 0x37;
                        break;
                    case kSpecial_Spider:
                        specialLine = 0x38;
                        break;
                    case kSpecial_Chunks:
                        specialLine = 0x31;
                        break;
                    case kSpecial_Heimlich:
                        specialLine = 0x2E;
                        break;
                    case kSpecial_Gargle:
                        specialLine = 0x30;
                        break;
                    case kSpecial_Sick:
                        specialLine = 0x3D;
                        break;
                    case kSpecial_ShellCracker:
                        specialLine = 0x3F;
                        break;
                    case kSpecial_Deathwish:
                        specialLine = 0x3E;
                        break;
                    case kSpecial_IronLung:
                        specialLine = 0x4A;
                        break;
                    case kSpecial_MultipleFracture:
                        specialLine = 0x43;
                        break;
                    case kSpecial_Roadkill:
                        specialLine = 0x29;
                        break;
                    case kSpecial_None:
                    case kSpecial_Unnamed:
                        specialLine = -1;
                        break;
                    }
                    if (trick->special == kSpecial_Unnamed) {
                        specialLine = 0x3D;
                    }
                    if (trick->postSpin) {
                        switch (trick->postSpin) {
                        case 0:
                            spinBit = 0x1;
                            break;
                        case 1:
                            spinBit = 0x2;
                            break;
                        case 2:
                            spinBit = 0x4;
                            break;
                        case 3:
                            spinBit = 0x8;
                            break;
                        case 4:
                            spinBit = 0x10;
                            break;
                        case 5:
                            spinBit = 0x20;
                            break;
                        case 6:
                            spinBit = 0x40;
                            break;
                        case 7:
                            spinBit = 0x80;
                            break;
                        case 8:
                            spinBit = 0x100;
                            break;
                        case 9:
                            spinBit = 0x200;
                            break;
                        case 10:
                            spinBit = 0x400;
                            break;
                        }
                    }
                    TrickSpeechAccepted = addTrickNameEvent(spinBit, railBit, flipBit, offAxisFlipBit, flipCountBit,
                        grabLine, specialLine, sideBits);
                    if (TrickSpeechAccepted) {
                        NumTrickNamesSaid++;
                        if (trick->lateGrab) {
                            grabLine = -1;
                            switch (trick->lateGrab) {
                            case kGrab_None:
                                break;
                            case kGrab_Combo:
                                grabLine = 0x1E;
                                break;
                            case kGrab_CanadianBacon:
                                grabLine = 0xF;
                                break;
                            case kGrab_ChickenSalad:
                                grabLine = 0x15;
                                break;
                            case kGrab_Crail:
                                grabLine = 0x10;
                                break;
                            case kGrab_Cross:
                                grabLine = 0x2C;
                                break;
                            case kGrab_Experimental:
                                grabLine = 0x19;
                                break;
                            case kGrab_FlyingSquirrel:
                                grabLine = 0x7;
                                break;
                            case kGrab_Iguana:
                                grabLine = 0x11;
                                break;
                            case kGrab_Indy:
                                grabLine = 0x4;
                                break;
                            case kGrab_Japan:
                                grabLine = 0xA;
                                break;
                            case kGrab_Lein:
                                grabLine = 0x12;
                                break;
                            case kGrab_Melancholy:
                                grabLine = 0x13;
                                break;
                            case kGrab_Method:
                                grabLine = 0x5;
                                break;
                            case kGrab_Mute:
                                grabLine = 0x3;
                                break;
                            case kGrab_Nosegrab:
                                grabLine = 0x1;
                                break;
                            case kGrab_Nuclear:
                                grabLine = 0x16;
                                break;
                            case kGrab_RoastBeef:
                                grabLine = 0x17;
                                break;
                            case kGrab_Rocket:
                                grabLine = 0xB;
                                break;
                            case kGrab_Seatbelt:
                                grabLine = 0x9;
                                break;
                            case kGrab_Skunk:
                                grabLine = 0x68;
                                break;
                            case kGrab_Slob:
                                grabLine = 0xC;
                                break;
                            case kGrab_Spaghetti:
                                grabLine = 0x18;
                                break;
                            case kGrab_Stiffy:
                                grabLine = 0x8;
                                break;
                            case kGrab_Stalefish:
                                grabLine = 0x6;
                                break;
                            case kGrab_Stalemaskey:
                                grabLine = 0x14;
                                break;
                            case kGrab_SwissCheese:
                                grabLine = 0xE;
                                break;
                            case kGrab_Tailgrab:
                                grabLine = 0x2;
                                break;
                            case kGrab_CanadianBackBacon:
                                grabLine = 0x6F;
                                break;
                            case kGrab_RubberChickenSalad:
                                grabLine = 0x70;
                                break;
                            case kGrab_HolyCrail:
                                grabLine = 0x23;
                                break;
                            case kGrab_CrossTheRoad:
                                grabLine = 0x71;
                                break;
                            case kGrab_UnethicalExperimental:
                                grabLine = 0x72;
                                break;
                            case kGrab_SkinnedFlyingSquirrel:
                                grabLine = 0x73;
                                break;
                            case kGrab_IguanaKabob:
                                grabLine = 0x74;
                                break;
                            case kGrab_SinfulIndy:
                                grabLine = 0x75;
                                break;
                            case kGrab_MadeInJapan:
                                grabLine = 0x76;
                                break;
                            case kGrab_MeanLein:
                                grabLine = 0x77;
                                break;
                            case kGrab_GleefulMelancholy:
                                grabLine = 0x78;
                                break;
                            case kGrab_MethodMadness:
                                grabLine = 0x79;
                                break;
                            case kGrab_Mutation:
                                grabLine = 0x7A;
                                break;
                            case kGrab_Nosebleed:
                                grabLine = 0x7B;
                                break;
                            case kGrab_NuclearReactor:
                                grabLine = 0x7C;
                                break;
                            case kGrab_RoastBeefJerky:
                                grabLine = 0x7D;
                                break;
                            case kGrab_RocketBooster:
                                grabLine = 0x7E;
                                break;
                            case kGrab_BuckledSeatbelt:
                                grabLine = 0x7F;
                                break;
                            case kGrab_FunkySkunk:
                                grabLine = 0x80;
                                break;
                            case kGrab_TotalSlob:
                                grabLine = 0x81;
                                break;
                            case kGrab_MeatballedSpaghetti:
                                grabLine = 0x82;
                                break;
                            case kGrab_IffyStiffy:
                                grabLine = 0x83;
                                break;
                            case kGrab_FiletOStalefish:
                                grabLine = 0x84;
                                break;
                            case kGrab_FreshStalemaskey:
                                grabLine = 0x85;
                                break;
                            case kGrab_RipeSwissCheese:
                                grabLine = 0x86;
                                break;
                            case kGrab_TailWag:
                                grabLine = 0x87;
                                break;
                            case kGrab_CanCan:
                                grabLine = 0x88;
                                break;
                            case kGrab_HeelClicker:
                                grabLine = 0x89;
                                break;
                            case kGrab_CliffHanger:
                                grabLine = 0x8A;
                                break;
                            case kGrab_SuperMan:
                                grabLine = 0x8B;
                                break;
                            case kGrab_SadSack:
                                grabLine = 0x8C;
                                break;
                            case kGrab_HandInHand:
                                grabLine = 0x8D;
                                break;
                            case kGrab_PaddleWheel:
                                grabLine = 0x8E;
                                break;
                            case kGrab_Scooter:
                                grabLine = 0x8F;
                                break;
                            case kGrab_GutBuster:
                                grabLine = 0x90;
                                break;
                            case kGrab_Magician:
                                grabLine = 0x91;
                                break;
                            case kGrab_ProperPropeller:
                                grabLine = 0x92;
                                break;
                            case kGrab_BodyBoard:
                                grabLine = 0x93;
                                break;
                            case kGrab_NacNac:
                                grabLine = 0x94;
                                break;
                            case kGrab_Indian:
                                grabLine = 0x95;
                                break;
                            case kGrab_BarHop:
                                grabLine = 0x96;
                                break;
                            case kGrab_Nothing:
                                grabLine = 0x97;
                                break;
                            case kGrab_Blender:
                                grabLine = 0x98;
                                break;
                            case kGrab_Judo:
                                grabLine = 0x99;
                                break;
                            case kGrab_Footloose:
                                grabLine = 0x9A;
                                break;
                            case kGrab_Benihana:
                                grabLine = 0x9B;
                                break;
                            case kGrab_TheRake:
                                grabLine = 0x9C;
                                break;
                            case kGrab_FrogHop:
                                grabLine = 0x9D;
                                break;
                            case kGrab_Torpedo:
                                grabLine = 0x9E;
                                break;
                            case kGrab_NearMiss:
                                grabLine = 0x9F;
                                break;
                            case kGrab_Cordova:
                                grabLine = 0xA0;
                                break;
                            case kGrab_HartAttack:
                                grabLine = 0xA1;
                                break;
                            case kGrab_Mulisha:
                                grabLine = 0xA2;
                                break;
                            case kGrab_LazyBoy:
                                grabLine = 0xA3;
                                break;
                            case kGrab_Madonna:
                                grabLine = 0xA4;
                                break;
                            case kGrab_Airwalk:
                                grabLine = 0xA5;
                                break;
                            case kGrab_IronCross:
                                grabLine = 0xA6;
                                break;
                            case kGrab_Dervish:
                                grabLine = 0xA7;
                                break;
                            case kGrab_TripleH:
                                grabLine = 0xA8;
                                break;
                            case kGrab_FloorBoard:
                                grabLine = 0xA9;
                                break;
                            case kGrab_CoffinRoll:
                                grabLine = 0xAA;
                                break;
                            case kGrab_StuntMan:
                                grabLine = 0xAB;
                                break;
                            case kGrab_Worm:
                                grabLine = 0xAC;
                                break;
                            case kGrab_PirouetteGrind:
                                grabLine = 0xAD;
                                break;
                            case kGrab_BroncoBuster:
                                grabLine = 0xAE;
                                break;
                            case kGrab_WalkingTheDog:
                                grabLine = 0xAF;
                                break;
                            case kGrab_SuperManBarspin:
                                grabLine = 0xB0;
                                break;
                            case kGrab_PommelMe:
                                grabLine = 0xB1;
                                break;
                            case kGrab_HeadSpin2Poseur:
                                grabLine = 0xB2;
                                break;
                            case kGrab_LaLaLaLockStep:
                                grabLine = 0xB3;
                                break;
                            case kGrab_Guillotine:
                                grabLine = 0xB4;
                                break;
                            case kGrab_SoulGrind:
                                grabLine = 0xB5;
                                break;
                            case kGrab_Hang10Backflip:
                                grabLine = 0xB6;
                                break;
                            case kGrab_AerialSpock540:
                                grabLine = 0xB7;
                                break;
                            }
                            if (grabLine == -1) {
                                switch (trick->lateGrab) {
                                case kGrab_CanadianBacon:
                                    specialLine = 0x67;
                                    break;
                                case kGrab_ChickenSalad:
                                    specialLine = 0x69;
                                    break;
                                case kGrab_Crail:
                                    specialLine = 0x6A;
                                    break;
                                case kGrab_Cross:
                                    specialLine = 0x6B;
                                    break;
                                case kGrab_Experimental:
                                    specialLine = 0x6C;
                                    break;
                                case kGrab_FlyingSquirrel:
                                    specialLine = 0x48;
                                    break;
                                case kGrab_Iguana:
                                    specialLine = 0x44;
                                    break;
                                case kGrab_Indy:
                                    specialLine = 0x45;
                                    break;
                                case kGrab_Japan:
                                    specialLine = 0x3A;
                                    break;
                                case kGrab_Lein:
                                    specialLine = 0x46;
                                    break;
                                case kGrab_Melancholy:
                                    specialLine = 0x49;
                                    break;
                                case kGrab_Method:
                                    specialLine = 0x24;
                                    break;
                                case kGrab_Mute:
                                    specialLine = 0x3B;
                                    break;
                                case kGrab_Nosegrab:
                                    specialLine = 0x25;
                                    break;
                                case kGrab_Nuclear:
                                    specialLine = 0x34;
                                    break;
                                case kGrab_RoastBeef:
                                    specialLine = 0x26;
                                    break;
                                case kGrab_Rocket:
                                    specialLine = 0x28;
                                    break;
                                case kGrab_Seatbelt:
                                    specialLine = 0x3C;
                                    break;
                                case kGrab_Skunk:
                                    specialLine = 0x2F;
                                    break;
                                case kGrab_Slob:
                                    specialLine = 0x41;
                                    break;
                                case kGrab_Spaghetti:
                                    specialLine = 0x35;
                                    break;
                                case kGrab_Stiffy:
                                    specialLine = 0x36;
                                    break;
                                case kGrab_Stalefish:
                                    specialLine = 0x42;
                                    break;
                                case kGrab_Stalemaskey:
                                    specialLine = 0x40;
                                    break;
                                case kGrab_SwissCheese:
                                    specialLine = 0x47;
                                    break;
                                case kGrab_Tailgrab:
                                    specialLine = 0x4E;
                                    break;
                                case kGrab_CanadianBackBacon:
                                    specialLine = 0x4D;
                                    break;
                                case kGrab_RubberChickenSalad:
                                    specialLine = 0x4C;
                                    break;
                                case kGrab_HolyCrail:
                                    specialLine = 0x4B;
                                    break;
                                case kGrab_CrossTheRoad:
                                    specialLine = 0x2A;
                                    break;
                                case kGrab_UnethicalExperimental:
                                    specialLine = 0x27;
                                    break;
                                case kGrab_SkinnedFlyingSquirrel:
                                    specialLine = 0x4F;
                                    break;
                                case kGrab_IguanaKabob:
                                    specialLine = 0x37;
                                    break;
                                case kGrab_SinfulIndy:
                                    specialLine = 0x38;
                                    break;
                                case kGrab_MadeInJapan:
                                    specialLine = 0x31;
                                    break;
                                case kGrab_MeanLein:
                                    specialLine = 0x2E;
                                    break;
                                case kGrab_GleefulMelancholy:
                                    specialLine = 0x30;
                                    break;
                                case kGrab_MethodMadness:
                                    specialLine = 0x3D;
                                    break;
                                case kGrab_Mutation:
                                    specialLine = 0x3F;
                                    break;
                                case kGrab_Nosebleed:
                                    specialLine = 0x3E;
                                    break;
                                case kGrab_NuclearReactor:
                                    specialLine = 0x4A;
                                    break;
                                case kGrab_RoastBeefJerky:
                                    specialLine = 0x43;
                                    break;
                                case kGrab_RocketBooster:
                                    specialLine = 0x29;
                                    break;
                                case kGrab_None:
                                case kGrab_BuckledSeatbelt:
                                    specialLine = -1;
                                    break;
                                }
                            }
                            addLateGrabEvent(grabLine);
                        }
                    }
                }
            }
        }
        if (ShouldSay(this, REMARK_SHOWOFF_REMARK) &&
            (gGameData.Roster.Mode == kGameModeCircuitShowoff || gGameData.Roster.Mode == kGameModePracticeShowoff)) {
            addShowoffRemarkEvent(1);
        }
    }
}
#endif

INCLUDE_RODATA("sound/ssxSpeech", jtbl_003A2CB0);

INCLUDE_ASM("sound/ssxSpeech", SetRoundBits__FPiiii);
#ifdef SKIP_ASM
// Descriptive name: Works out the announcer's speech bits for the heat, the course and the mode.
void SetRoundBits(int* mask, int heat, int course, int mode)
{
    switch (mode) {
    case kGameModeCircuitRace:
        switch (heat) {
        case kHeat_QuarterFinal:
            *mask = kSpeechRound_First;
            break;
        case kHeat_SemiFinal:
            *mask = kSpeechRound_SemiFinal;
            break;
        case kHeat_Final:
            if (course == kVenueAlohaIceJam) {
                *mask = kSpeechRound_FinalAlohaIceJam;
            } else {
                *mask = kSpeechRound_Final;
            }
            break;
        default:
            *mask = 0;
            break;
        }
        if (mode == kGameModeCircuitRace) {
            *mask |= kSpeechRound_CircuitRace;
        }
        break;
    case kGameModeCircuitShowoff:
        if (course == kVenuePipedream) {
            *mask = kSpeechRound_ShowoffPipedream;
        } else {
            *mask = kSpeechRound_Showoff;
        }
        if (mode == kGameModeCircuitShowoff) {
            *mask |= kSpeechRound_CircuitShowoff;
        }
        break;
    case kGameModePracticeRace:
    case kGameModePracticeShowoff:
    case kGameModePracticeTimedRace:
        *mask = kSpeechRound_First;
        break;
    case kGameModeLesson:
    default:
        *mask = 0;
        break;
    }
    *mask |= kSpeechRound_Any;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayScoreEvent__FP8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
void SayScoreEvent(cBXAudio* audio, cBoarder* rider, int type, int value)
{
    if (rider && rider->FinishTime < 0 && gGameData.Roster.Mode != kGameModeLesson &&
        gGameData.Roster.Mode != kGameModePracticeFreeride &&
        rider == audio->GetFocusRider(-1) && !audio->ReplayMode() && ShouldSay(audio, REMARK_SCORE_EVENT)) {
        int event = 0;
        switch (type) {
        case kHFX_TrickMultiplier:
            switch (value) {
            case 2:
                event |= kSpeechScore_Times2;
                break;
            case 3:
                event |= kSpeechScore_Times3;
                break;
            case 5:
                event |= kSpeechScore_Times5;
                break;
            }
            break;
        case kHFX_CheckpointTime:
            event |= kSpeechScore_CheckpointTime;
            break;
        case kHFX_EarnAirTimePoints:
            event |= kSpeechScore_AirTime;
            break;
        case kHFX_Frag:
            event |= kSpeechScore_Knockdown;
            break;
        case kHFX_None:
        case kHFX_LosePoints:
        case kHFX_EarnPoints:
        case kHFX_EarnRepeatPoints:
            break;
        }
        if (event) {
            addScoreLineEvent(event);
        }
        if (type == 14 || type == kHFX_EarnComboPoints) {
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
            addComboEvent(amount);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayRepeatedTrick__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void SayRepeatedTrick(cBXAudio* audio, cBoarder* rider)
{
    if (rider->FinishTime < 0 &&
        ShouldSay(audio, REMARK_REPEATED_TRICK) &&
        gGameData.Roster.Mode != kGameModeLesson &&
        !audio->ReplayMode()) {
        addRepeatedTrickEvent();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayUberTrick__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void SayUberTrick(cBXAudio* audio, cBoarder* rider)
{
    if (rider->FinishTime < 0 &&
        ShouldSay(audio, REMARK_UBER_TRICK) &&
        gGameData.Roster.Mode != kGameModeLesson &&
        !audio->ReplayMode()) {
        addUberTrickEvent();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayEventStart__FP8cBXAudio);
#ifdef SKIP_ASM
// Announces the event and the track.
// Descriptive name: Sends the announcer's speech events for the start of an event, by its type, track and round.
void SayEventStart(cBXAudio* audio)
{
    if (!ShouldSay(audio, REMARK_EVENT_START)) {
        return;
    }
    tRaceRoster* roster = gGameData.getRoster();
    if (roster->Mode != kGameModeLesson && !audio->ReplayMode()) {
        int round;
        int event;
        int track;
        int kind;
        switch (roster->Mode) {
        case kGameModePracticeRace:
            event = kSpeechEvent_Single;
            kind = kSpeechEventType_Race;
            break;
        case kGameModePracticeTimedRace:
            event = kSpeechEvent_Single;
            kind = kSpeechEventType_Race;
            break;
        case kGameModePracticeShowoff:
            event = kSpeechEvent_Single;
            kind = kSpeechEventType_Showoff;
            break;
        case kGameModeCircuitRace:
            event = kSpeechEvent_Circuit;
            kind = kSpeechEventType_Race;
            break;
        case kGameModeCircuitShowoff:
            event = kSpeechEvent_Circuit;
            kind = kSpeechEventType_Showoff;
            break;
        case kGameModeLesson:
        default:
            event = 0;
            kind = 0;
            break;
        }
        event |= kSpeechEvent_Any;
        switch (gGameData.getRoster()->Course) {
        case kVenueGaribaldi:
            track = 0x400;
            break;
        case kVenueSnowdream:
            track = 1;
            break;
        case kVenueElysiumAlps:
            track = 2;
            break;
        case kVenueMesablanca:
            track = 4;
            break;
        case kVenueMerquryCity:
            track = 8;
            break;
        case kVenueTokyoMegaplex:
            track = 0x10;
            break;
        case kVenueAlohaIceJam:
            track = 0x20;
            break;
        case kVenuePipedream:
            track = 0x40;
            break;
        case kVenueUntracked:
            track = 0x80;
            break;
        case kVenueAlaska:
            track = 0x800;
            break;
        case kVenueBigAirDome:
        case kVenueTrickTutorial:
        default:
            track = 0;
            break;
        }
        SetRoundBits(&round, gGameData.getHeat(), gGameData.getRoster()->Course,
                      gGameData.getRoster()->Mode);
        addEventIntroEvent(event, track, kind);
        if (round & kSpeechRound_First) {
            addFirstRoundEvent(event, track, kind);
        } else {
            addRoundEvent(event, kind, round);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayRiderAngry__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
void cBXAudio::SayRiderAngry(cBoarder* rider, cBoarder* opponent)
{
    if (rider->FinishTime < 0 &&
        !ReplayMode() &&
        gGameData.Roster.Mode != kGameModeLesson &&
        ShouldSay(this, REMARK_RIDER_ANGRY) &&
        opponent->Driver == kDriver_Player) {
        addRiderAngryEvent();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayPathEvent22__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayPathEvent22(cBoarder* rider)
{
    if (rider->FinishTime < 0 &&
        !ReplayMode() &&
        gGameData.Roster.Mode != kGameModeLesson &&
        ShouldSay(this, REMARK_PATH_EVENT_22) &&
        rider == GetFocusRider(-1)) {
        addPathEvent22Event();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayUberStart__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: sayUberStartEvent. The return value it passes on is why retail doesn't end with a tail call (82.5% with
// the call in place).
static inline int sayUberStartEvent()
{
    return addUberStartEvent();
}

void cBXAudio::SayUberStart(cBoarder* rider)
{
    if (rider->FinishTime < 0 &&
        !ReplayMode() &&
        gGameData.Roster.Mode != kGameModeLesson &&
        ShouldSay(this, REMARK_UBER_START) &&
        rider == GetFocusRider(-1) &&
        rider->RiderMetrix.Totals.NumUberTricks < 6) {
        sayUberStartEvent();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayRiderCollision__FP8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// Descriptive name: has the announcer comment that the focused rider ran into another, by how the two get on.
void SayRiderCollision(cBXAudio* audio, cBoarder* rider, cBoarder* opponent)
{
    if (opponent->FinishTime < 0 &&
        !audio->ReplayMode() &&
        gGameData.Roster.Mode != kGameModeLesson &&
        ShouldSay(audio, REMARK_RIDER_COLLISION) &&
        rider == audio->GetFocusRider(-1)) {
        int relation = gpAggressionManager->getRelation(rider->Entry->Rider, opponent->Entry->Rider);
        int relationBit = 0;
        switch (relation) {
        case RELATION_NEUTRAL:
            relationBit = kSpeechRelation_Neutral;
            break;
        case RELATION_RIVAL:
            relationBit = kSpeechRelation_Rival;
            break;
        case RELATION_FRIEND:
            relationBit = kSpeechRelation_Friend;
            break;
        }
        addRiderCollisionEvent(relationBit);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayBigJump__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::SayBigJump(cBoarder* rider, int isNaturalAir)
{
    if (rider->FinishTime < 0 &&
        !ReplayMode() &&
        gGameData.Roster.Mode != kGameModeLesson &&
        ShouldSay(this, REMARK_BIG_JUMP) &&
        !(rider->Velocity.Vector.Z < 30.0f * 44.704f) &&
        rider == GetFocusRider(-1)) {
        addBigJumpEvent(isNaturalAir == 1 ? 2 : 1);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayFinishLine__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayFinishLine(cBoarder* rider)
{
    if (rider->FinishTime < 0 &&
        !ReplayMode() &&
        gGameData.Roster.Mode != kGameModeLesson &&
        rider == GetFocusRider(-1) &&
        MusicSection &&
        ShouldSay(this, REMARK_FINISH_LINE)) {
        addFinishLineEvent();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SetRankingBits__FPiii);
#ifdef SKIP_ASM
// Descriptive name: sets the bits for a change from the ranking previous to current.
void SetRankingBits(int* mask, int previous, int current)
{
    previous++;
    switch (current) {
    case 0:
        *mask = 1;
        if (previous == 6) {
            *mask = 0x101;
        }
        *mask |= 0x400000;
        break;
    case 1:
        *mask = 2;
        if (previous == 1) {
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
        if (previous == 1) {
            *mask = 0x4090;
        }
        break;
    default:
        *mask = 0;
        break;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetRankSpeechParm__FP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the speech parameter for a rider's rank.
int GetRankSpeechParm(cBoarder* rider)
{
    int size;
    if (rider->Entry->Rank >= 5) {
        size = 9;
    } else if (rider->Entry->Rank >= 2) {
        size = 0xA;
    } else {
        size = 0xC;
    }
    return size;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayRankingChange__8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
// Descriptive name: sayRankingEvent, like sayUberStartEvent (96.3% with the call in place).
static inline int sayRankingEvent(const int& player, const int& ranking, const int& size)
{
    return addRankingEvent(player, ranking, size);
}

void cBXAudio::SayRankingChange(cBoarder* rider, int previous, int current)
{
    if (rider->FinishTime < 0 &&
        ShouldSay(this, REMARK_RANKING_CHANGE) &&
        gGameData.Roster.Mode != kGameModeLesson &&
        !ReplayMode() &&
        cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated >= 2 &&
        rider == GetFocusRider(-1)) {
        int player = 0;
        if (reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Game->getView(0)->Boarder) == rider) {
            player = 1;
        } else if (reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Game->getView(1)->Boarder) == rider) {
            player = 2;
        }
        int ranking;
        SetRankingBits(&ranking, previous, current);
        sayRankingEvent(player, ranking, GetRankSpeechParm(rider));
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayPunch__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: sayPunchEvent, like sayUberStartEvent (80.1% with the call in place).
static inline int sayPunchEvent()
{
    return addPunchEvent();
}

void SayPunch(cBXAudio* audio, cBoarder* rider)
{
    if (rider->FinishTime < 0 &&
        ShouldSay(audio, REMARK_PUNCH) &&
        gGameData.Roster.Mode != kGameModeLesson &&
        !audio->ReplayMode() &&
        rider == audio->GetFocusRider(-1)) {
        sayPunchEvent();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayWipeout__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayWipeout(cBoarder* rider)
{
    if (rider->FinishTime < 0 && !ReplayMode()) {
        tRaceRoster* roster = gGameData.getRoster();
        if (roster->Mode != kGameModeLesson && rider == GetFocusRider(-1)) {
            if (ShouldSay(this, REMARK_WIPEOUT)) {
                addWipeoutEvent(GetRankSpeechParm(rider));
            }
            if (ShouldSay(this, REMARK_SHOWOFF_REMARK) &&
                (roster->Mode == kGameModeCircuitShowoff || roster->Mode == kGameModePracticeShowoff)) {
                addShowoffRemarkEvent(2);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayTurboUse__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayTurboUse(cBoarder* rider)
{
    if (rider->FinishTime < 0 &&
        ShouldSay(this, REMARK_TURBO_USE) &&
        gGameData.Roster.Mode != kGameModeLesson &&
        !ReplayMode()) {
        addTurboUseEvent(1);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayTurboDeny__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayTurboDeny(cBoarder* rider)
{
    if (rider->FinishTime < 0 &&
        ShouldSay(this, REMARK_TURBO_DENY) &&
        gGameData.Roster.Mode != kGameModeLesson &&
        !ReplayMode()) {
        addTurboDenyEvent(2);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayCheckpoint__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayCheckpoint(cBoarder* rider)
{
    if (rider->FinishTime < 0 && !ReplayMode()) {
        tRaceRoster* roster = gGameData.getRoster();
        if (roster->Mode != kGameModeLesson && rider->Driver == kDriver_Player) {
            NumCheckpoints[rider->ViewIndex]++;
            if (rider == GetFocusRider(-1) && ShouldSay(this, REMARK_CHECKPOINT) &&
                roster->Mode >= kGameModePracticeRace &&
                roster->Mode < kGameModeLesson) {
                addCheckpointEvent(1, (1 << (NumCheckpoints[rider->ViewIndex] + 1)) | 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayTenSecondsLeft__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void SayTenSecondsLeft(cBXAudio* audio, cBoarder* rider)
{
    if (rider->FinishTime < 0 &&
        ShouldSay(audio, REMARK_TEN_SECONDS) &&
        gGameData.Roster.Mode != kGameModeLesson &&
        !audio->ReplayMode()) {
        addTenSecondsLeftEvent();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayTimeUp__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayTimeUp()
{
    if (ShouldSay(this, REMARK_TIME_UP) &&
        gGameData.Roster.Mode != kGameModeLesson &&
        !ReplayMode()) {
        addTimeUpEvent();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlaySpeedBoost__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void PlaySpeedBoost(cBXAudio* audio, cBoarder* rider)
{
    if (!audio->ReplayMode() && rider->Driver == kDriver_Player) {
        audio->SFX_Begin(SOUND_BANK_MAIN, 0x73);
        audio->OPTS_VolControl(audio->GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        audio->SFX_End();
        addSpeedBoostEvent(2);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_00234308__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00234308(cBXAudio* audio, cBoarder* rider)
{
    if (!audio->ReplayMode() && rider->Driver == kDriver_Player) {
        audio->SFX_Begin(SOUND_BANK_MAIN, 0x72);
        audio->OPTS_VolControl(audio->GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        audio->SFX_End();
        func_0022EED8(1);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayPathEvent19Or20__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::SayPathEvent19Or20(cBoarder* rider, int which)
{
    if (!ReplayMode() &&
        rider->FinishTime < 0 &&
        rider->Driver == kDriver_Player &&
        gGameData.Roster.Mode != kGameModeLesson &&
        ShouldSay(this, REMARK_PATH_EVENT_19_OR_20)) {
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
        addPathEvent19Or20Event(parameter);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayPathEvent21__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::SayPathEvent21(cBoarder* rider, int)
{
    if (!ReplayMode() &&
        rider->FinishTime < 0 &&
        rider->Driver == kDriver_Player &&
        gGameData.Roster.Mode != kGameModeLesson &&
        ShouldSay(this, REMARK_PATH_EVENT_21)) {
        addPathEvent21Event();
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetRiderSpeakerBit__FP8cBoarder);
#ifdef SKIP_ASM
// The rider's character as the speaker of a sentence.
int GetRiderSpeakerBit(cBoarder* rider)
{
    switch (rider->Entry->Speaker) {
    case RIDER_EDDIE:
        return 0x40;
    case RIDER_KAORI:
        return 0x10;
    case RIDER_LUTHER:
        return 0x20;
    case RIDER_MAC:
        return 1;
    case RIDER_MOBY:
        return 2;
    case RIDER_ZOE:
        return 8;
    case RIDER_JP:
        return 0x400;
    case RIDER_ELISE:
        return 4;
    case RIDER_PSYMON:
        return 0x100;
    case RIDER_SEEIAH:
        return 0x800;
    case RIDER_BRODI:
        return 0x80;
    case RIDER_MARISOL:
        return 0x200;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", GetRiderSubjectBit__FP8cBoarder);
#ifdef SKIP_ASM
// The rider's character as the one spoken to.
int GetRiderSubjectBit(cBoarder* rider)
{
    switch (rider->Entry->Speaker) {
    case RIDER_EDDIE:
        return 0x40;
    case RIDER_KAORI:
        return 0x10;
    case RIDER_LUTHER:
        return 0x20;
    case RIDER_MAC:
        return 1;
    case RIDER_MOBY:
        return 2;
    case RIDER_ZOE:
        return 8;
    case RIDER_JP:
        return 0x400;
    case RIDER_ELISE:
        return 4;
    case RIDER_PSYMON:
        return 0x100;
    case RIDER_SEEIAH:
        return 0x800;
    case RIDER_BRODI:
        return 0x80;
    case RIDER_MARISOL:
        return 0x200;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PositionChangeSpeech__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// Two riders near each other meet: one of them talks to the other.
void cBXAudio::PositionChangeSpeech(cBoarder* rider, cBoarder* opponent)
{
    if (cAppMan::TheAppMan->Game->AI->Tick - EventStartTick < 600) {
        return;
    }
    if (rider->FinishTime >= 0 || opponent->FinishTime >= 0) {
        return;
    }
    cBoarder* focus = GetFocusRider(-1);
    if ((rider->Driver == kDriver_Player || opponent->Driver == kDriver_Player || rider == focus ||
         opponent == focus) &&
        SPEECH_IsReady(SPEECH_CHARACTER)) {
        int view = CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius);
        if (view >= 0 && view == CameraInRange(static_cast<const t4Vector&>(opponent->Position), gRiderHearingRadius)) {
            int riderTalks = 0;
            int opponentTalks = 0;
            if (rider->Driver == kDriver_Player || rider == focus) {
                riderTalks = 1;
            } else if (gpAggressionManager->getRelation(rider->Entry->Rider,
                opponent->Entry->Rider) == RELATION_FRIEND ||
                (rider->Slots[opponent->AIIndex].Unknown10 > 60.0f && rider->Slots[opponent->AIIndex].Unknown1C > 0)) {
                riderTalks = 1;
            }
            if (opponent->Driver == kDriver_Player || opponent == focus) {
                opponentTalks = 1;
            } else if (gpAggressionManager->getRelation(opponent->Entry->Rider,
                rider->Entry->Rider) == RELATION_FRIEND || opponent->Slots[rider->AIIndex].Unknown10 > 60.0f) {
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
                        int close = IsAngryAt(this, rider, opponent);
                        int speaker = GetRiderSpeakerBit(rider);
                        int listener = GetRiderSubjectBit(opponent);
                        if (close) {
                            addAngryPassingEvent(speaker, listener);
                        } else {
                            addPassingEvent(speaker, listener);
                        }
                        SPEECH_SetRequest(SPEECH_CHARACTER, &rider->Position, 0, rider->Entry->Speaker, 0.0f);
                    } else {
                        int close = IsAngryAt(this, opponent, rider);
                        int speaker = GetRiderSpeakerBit(opponent);
                        int listener = GetRiderSubjectBit(rider);
                        if (close) {
                            addAngryPassedEvent(speaker, listener);
                        } else {
                            addPassedEvent(speaker, listener);
                        }
                        SPEECH_SetRequest(SPEECH_CHARACTER, &opponent->Position, 0, opponent->Entry->Speaker, 0.0f);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PurgeSpeechIfPlaying__FP8cBXAudioi);
#ifdef SKIP_ASM
// Stops the riders' channel if `speaker` is the one speaking; whether the channel is free.
// Descriptive name: Stops the riders' speech if this character is speaking.
int PurgeSpeechIfPlaying(cBXAudio* audio, int speaker)
{
    int handle = audio->STREAM_GetCurrActiveSampleHandle(audio->SPEECH_GetStreamHandle(SPEECH_CHARACTER));
    if (handle < 0) {
        return 1;
    }
    cBankMonitorInstance* instance = audio->BANKMONITOR_GetHandle(handle, static_cast<eMonitorType>(3));
    if (instance && reinterpret_cast<int>(instance->mPtr) == speaker) {
        audio->ClearAndPurge(SPEECH_CHARACTER);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", IsAngryAt__FP8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
int IsAngryAt(cBXAudio* audio, cBoarder* rider, cBoarder* opponent)
{
    int relation = gpAggressionManager->getRelation(rider->Entry->Rider, opponent->Entry->Rider);
    int result = 0;
    switch (relation) {
    case RELATION_NEUTRAL:
    case RELATION_FRIEND:
        if ((rider->PissedOff && rider->PissedAIIndex == opponent->AIIndex) ||
            rider->Slots[opponent->AIIndex].Unknown10 > 60.0f) {
            result = 1;
        }
        break;
    case RELATION_RIVAL:
        result = 1;
        break;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayBumpSpeech__FP8cBXAudioP8cBoarderT1ii);
#ifdef SKIP_ASM
// One rider knocks the other down.
// Descriptive name: Lets one of two riders speak after one hits the other.
void PlayBumpSpeech(cBXAudio* audio, cBoarder* rider, cBoarder* opponent, int hard, int quiet)
{
    if (rider->FinishTime >= 0 || opponent->FinishTime >= 0) {
        return;
    }
    PurgeSpeechIfPlaying(audio, opponent->Entry->Speaker);
    if (!audio->SPEECH_IsReady(SPEECH_CHARACTER)) {
        return;
    }
    int opponentHeard =
        audio->CameraInRange(static_cast<const t4Vector&>(opponent->Position), gRiderHearingRadius) >= 0;
    int riderHeard = audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0;
    if (!opponentHeard && !riderHeard) {
        return;
    }
    if (quiet && opponentHeard) {
        audio->SayHurt(opponent);
        return;
    }
    int opponentTalks = 0;
    if (opponentHeard && riderHeard) {
        opponentTalks = BXrand() & 1;
    } else if (riderHeard) {
        opponentTalks = 0; // already 0; retail has the move too (0x234DD4 and 0x234DE8)
    }
    cBoarder* focus = audio->GetFocusRider(-1);
    if (rider->Driver != kDriver_Player && opponent->Driver != kDriver_Player && rider != focus && opponent != focus) {
        if (opponentTalks) {
            audio->SayHurt(opponent);
        } else {
            audio->SayHurt(rider);
        }
        return;
    }
    int speaker;
    int line = 0x40;
    t4vect* position;
    int channel;
    if (!opponentTalks) {
        int close = IsAngryAt(audio, rider, opponent);
        position = &rider->Position;
        speaker = GetRiderSpeakerBit(rider);
        channel = rider->Entry->Speaker;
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
        int close = IsAngryAt(audio, opponent, rider);
        position = &opponent->Position;
        channel = 12;
        speaker = GetRiderSpeakerBit(opponent);
        if (close) {
            line |= 4;
        } else {
            line |= 8;
        }
    }
    addBumpEvent(speaker, line);
    audio->SPEECH_SetRequest(SPEECH_CHARACTER, position, 0, channel, 0.0f);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayToRider__FP8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// One rider talks to another.
void SayToRider(cBXAudio* audio, cBoarder* rider, cBoarder* opponent)
{
    if (rider->FinishTime < 0 && opponent->FinishTime < 0 && audio->SPEECH_IsReady(SPEECH_CHARACTER)) {
        cBoarder* focus = audio->GetFocusRider(-1);
        if (rider->Driver == kDriver_Player || opponent->Driver == kDriver_Player || rider == focus ||
            opponent == focus) {
            int view = audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius);
            if (view >= 0 &&
                view == audio->CameraInRange(static_cast<const t4Vector&>(opponent->Position), gRiderHearingRadius)) {
                addRiderToRiderEvent(GetRiderSpeakerBit(rider), GetRiderSubjectBit(opponent));
                audio->SPEECH_SetRequest(SPEECH_CHARACTER, &rider->Position, 0, rider->Entry->Speaker, 0.0f);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayHurt__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayHurt(cBoarder* rider)
{
    if (rider->FinishTime < 0) {
        PurgeSpeechIfPlaying(this, rider->Entry->Speaker);
        PurgeSpeechIfPlaying(this, 12);
        if (SPEECH_IsReady(SPEECH_CHARACTER) &&
            CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            int speaker = GetRiderSpeakerBit(rider);
            int which = 0x40;
            if (BXrand() & 1) {
                addHurtEvent(speaker, which);
            } else {
                addHurtEvent2(speaker, which);
            }
            SPEECH_SetRequest(SPEECH_CHARACTER, &rider->Position, 0, 13, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayJumpRemark__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::SayJumpRemark(cBoarder* rider, int isNaturalAir)
{
    if (rider->FinishTime < 0 && !(rider->AirPredictor.getTotalAirTime() < 3.0f) &&
        (rider->Driver == kDriver_Player || GetFocusRider(-1) == rider) && rider->FinishTime < 0 &&
        SPEECH_IsReady(SPEECH_CHARACTER)) {
        int speaker = GetRiderSpeakerBit(rider);
        if (CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            switch (isNaturalAir) {
            case 0:
                addLongJumpEvent(speaker);
                break;
            case 1:
                addNaturalAirEvent(speaker);
                break;
            }
            SPEECH_SetRequest(SPEECH_CHARACTER, &rider->Position, 0, rider->Entry->Speaker, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayGoodReaction__FP8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
// Descriptive name: the rider's remark for a good reaction, stronger from 0.65 up.
void SayGoodReaction(cBXAudio* audio, cBoarder* rider, float amount)
{
    if (rider->FinishTime < 0 && (rider->Driver == kDriver_Player || audio->GetFocusRider(-1) == rider) &&
        audio->SPEECH_IsReady(SPEECH_CHARACTER)) {
        int speaker = GetRiderSpeakerBit(rider);
        if (audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            if (amount >= 0.65f) {
                addGreatReactionEvent(speaker);
            } else {
                addGoodReactionEvent(speaker);
            }
            audio->SPEECH_SetRequest(SPEECH_CHARACTER, &rider->Position, 0, rider->Entry->Speaker, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayBumped__FP8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void SayBumped(cBXAudio* audio, cBoarder* rider, int which)
{
    if (rider->FinishTime < 0) {
        PurgeSpeechIfPlaying(audio, rider->Entry->Speaker);
        if (audio->SPEECH_IsReady(SPEECH_CHARACTER) &&
            audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            if (which) {
                addBumpedEvent(GetRiderSpeakerBit(rider));
                audio->SPEECH_SetRequest(SPEECH_CHARACTER, &rider->Position, 0, 13, 0.0f);
            } else {
                audio->SayHurt(rider);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayBadReaction__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the rider's remark for a bad reaction.
void SayBadReaction(cBXAudio* audio, cBoarder* rider)
{
    if (rider->FinishTime < 0 && (rider->Driver == kDriver_Player || audio->GetFocusRider(-1) == rider) &&
        audio->SPEECH_IsReady(SPEECH_CHARACTER)) {
        int speaker = GetRiderSpeakerBit(rider);
        if (audio->CameraInRange(static_cast<const t4Vector&>(rider->Position), gRiderHearingRadius) >= 0) {
            addBadReactionEvent(speaker);
            audio->SPEECH_SetRequest(SPEECH_CHARACTER, &rider->Position, 0, rider->Entry->Speaker, 0.0f);
        }
    }
}
#endif

void func_00235528()
{
}

INCLUDE_ASM("sound/ssxSpeech", StoreScriptHandle__Fi);
#ifdef SKIP_ASM
// Queues the handle of a tutorial sentence.
void StoreScriptHandle(int handle)
{
    Push(gpBXAudio->ScriptHandles, handle);
    gpBXAudio->SPEECH_SetHold(1, 0);
    gpBXAudio->ScriptHandleStored = 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", InitScriptSpeech__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::InitScriptSpeech()
{
    if (!ScriptSpeechReady) {
        ScriptSpeechReady = 1;
        ScriptHandles = new ("CharScriptSampleHandles", 0x10) cCircBuffer(20);
        ClearAndPurge(SPEECH_CHARACTER);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PurgeScriptSpeech__8cBXAudio);
#ifdef SKIP_ASM
// Stops the speech and frees its queue.
void cBXAudio::PurgeScriptSpeech()
{
    if (ScriptSpeechReady) {
        ClearAndPurge(SPEECH_CHARACTER);
        ScriptSpeechReady = 0;
        delete ScriptHandles;
        ScriptHandles = 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", QueueScriptLine__8cBXAudioi);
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

INCLUDE_ASM("sound/ssxSpeech", IsScriptLineReady__8cBXAudio);
#ifdef SKIP_ASM
bool cBXAudio::IsScriptLineReady()
{
    if (!ScriptSpeechReady) {
        return 1;
    }
    int handle = SPEECH_GetStreamHandle(SPEECH_CHARACTER);
    if (!STREAM_Requests(handle)) {
        return 1;
    }
    return STREAM_IsBufferFilled(handle, 500);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_00235778__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00235778(int)
{
}
#endif

INCLUDE_ASM("sound/ssxSpeech", PlayScriptEvent__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// Plays what a rider says or does: below 128 a sound of bank 7, below 256 one of two music events, from 1000 on a line
// of speech. When there is a speech queue, the lines waiting in it are given the rider's position and started.
void cBXAudio::PlayScriptEvent(cBoarder* rider, int event)
{
    if (!ScriptEventsOn) {
        return;
    }
    if (event < 1000) {
        if (event < 0x80) {
            SFX_Begin(SOUND_BANK_CHARACTER, event);
            OPTS_Viewport(GetClosestCamera(rider));
            OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Character));
            OPTS_Radius(gRiderHearingRadius, -1.0f);
            OPTS_Position(&rider->Position);
            ScriptSoundHandle = SFX_End();
        } else if (event < 0x100) {
            int musicEvent = event - 0x80;
            if (musicEvent == 0x50) {
                BindingsOn(rider);
            } else if (musicEvent == 0x51) {
                BindingsOff(rider);
            }
        }
    } else if (!ScriptSpeechReady) {
        SayScriptLine(this, rider, event, 0);
    } else if (ScriptHandles->Head != ScriptHandles->Tail) {
        int handle = Pop(ScriptHandles);
        while (handle != -2) {
            if (handle >= 0) {
                BANKMONITOR_GetHandle(handle, MONITOR_STREAM)->mPosition = &rider->Position;
                STREAM_ReleaseHold(SPEECH_GetStreamHandle(SPEECH_CHARACTER), handle);
            }
            handle = Pop(ScriptHandles);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", StopAISpeech__8cBXAudio);
#ifdef SKIP_ASM
// Stops the rider's sound and the speech.
void cBXAudio::StopAISpeech()
{
    BANKMONITOR_StopHandle(ScriptSoundHandle, 0.0f, MONITOR_BANK);
    ClearAndPurge(SPEECH_CHARACTER);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", SayScriptLine__FP8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
// Starts a line of speech at a rider, or at the first one when the line is queued without a rider.
void SayScriptLine(cBXAudio* audio, cBoarder* rider, int line, int queue)
{
    if (line < 1000) {
        return;
    }
    addScriptLineEvent(line);
    t4vect* position = 0;
    if (rider) {
        position = &rider->Position;
    } else if (queue) {
        position = &cAppMan::TheAppMan->Game->getRider(0)->Position;
    }
    if (queue) {
        audio->SPEECH_SetHold(1, -1);
        audio->ScriptHandleStored = 0;
        audio->SPEECH_SetRequest(SPEECH_CHARACTER, position, StoreScriptHandle, 0, 1500.0f);
        if (!audio->ScriptHandleStored) {
            Push(audio->ScriptHandles, -1);
        }
        Push(audio->ScriptHandles, -2);
        audio->SPEECH_SetHold(1, 0);
    } else {
        audio->SPEECH_SetRequest(SPEECH_CHARACTER, position, 0, 0, 1500.0f);
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", ShouldSay__FP8cBXAudioi);
#ifdef SKIP_ASM
int ShouldSay(cBXAudio* audio, int kind)
{
    int level = audio->SpeechAmount;
    if (audio->SpeechAmountLimit < level) {
        level = audio->SpeechAmountLimit;
    }
    return static_cast<int>(BXrand() & 0x3FF) < kLineChances[kind][level];
}
#endif

INCLUDE_ASM("sound/ssxSpeech", _GLOBAL_$I$gRiderHearingRadius);

INCLUDE_ASM("sound/ssxSpeech", func_00235E70__FP11cCircBufferi);

INCLUDE_ASM("sound/ssxSpeech", func_00235EC8__FPv);

INCLUDE_ASM("sound/ssxSpeech", func_00235F08__FPv);

INCLUDE_RODATA("sound/ssxSpeech", kLineChances);

INCLUDE_RODATA("sound/ssxSpeech", kTrickRemarkPoints);

// The unit's .data, at the end of the file (doc/data_sections.md).

