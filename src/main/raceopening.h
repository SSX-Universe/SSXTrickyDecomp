#ifndef MAIN_RACEOPENING_H
#define MAIN_RACEOPENING_H

class cBoarder;
class tRaceRoster;

// Descriptive names, both. A rider's number is an index into gRiderRecords, which has the names; RIDER_COUNT also stands for
// none.
// The constants of tEntryValue aren't known; those here only give the range of the values that occur. Enums: setupPlayer and
// setupComputer don't match with ints.
enum tRiderId {
    RIDER_NONE = -1,
    RIDER_EDDIE,
    RIDER_KAORI,
    RIDER_LUTHER,
    RIDER_MAC,
    RIDER_MOBY,
    RIDER_ZOE,
    RIDER_JP,
    RIDER_ELISE,
    RIDER_PSYMON,
    RIDER_SEEIAH,
    RIDER_BRODI,
    RIDER_MARISOL,
    RIDER_COUNT
};
// Descriptive names: what a rider is to another one. Each has one friend and one rival.
enum tRelation { RELATION_NEUTRAL, RELATION_FRIEND, RELATION_RIVAL };
enum tEntryValue {
    ENTRY_VALUE_NONE = -1,
    // CheatCharacter: the one hidden character, and no such character.
    CHEAT_CHARACTER_HIDDEN = 0,
    CHEAT_CHARACTER_NONE = 2,
    // The files that the hidden character and the Mallora cheat use, after those of the twelve riders.
    HEAD_FILE_HIDDEN = 12,
    BODY_FILE_HIDDEN = 12,
    SUIT_FILE_HIDDEN = 84,
    SUIT_FILE_MALLORA = 85,
    BOARD_FILE_MALLORA = 144,
    BOARD_FILE_HIDDEN = 145,
    ENTRY_VALUE_LAST = 0x91
};
// Descriptive names: a record of a race's opening (an index into gRaceRecordVariants), and how it is shown. Enums, for the match.
enum tRaceRecord { RACERECORD_NONE = 0x1AD };
enum tRaceView { RACEVIEW_NONE = 0x39 };
// Descriptive names: who a part of an opening is played by, a key into kRaceSequenceAssets, and the bank of the
// animation it gives.
enum tRacePerformer { RACEPERFORMER_NONE = 13 };
enum tRaceSequence { RACESEQUENCE_NONE = 0x300 };
enum tRaceAnimBank { RACEANIMBANK_NONE = 0x1BF };

// A mode of tRaceLoadList, which says what camera animation and riders to load. Descriptive names, after the views that the
// tables of raceopening_data.inc give each (kRaceViewNames). The rivals are counted in the order of the roster.
enum tRaceLoadModeId {
    kRaceLoadMode_Loaded = 0, // RaceLoaded, FreeLoaded, ShowLoaded
    kRaceLoadMode_Course = 1, // STG_VEN_1, STG_COM_1, PIPE_VEN; our reading of VEN, not certain
    kRaceLoadMode_Gate = 2, // GAT_6COM_1, GAT_SO, CRD_1
    kRaceLoadMode_Win = 3, // FL_WIN_1 and on
    kRaceLoadMode_Lose = 4, // FL_LOS_1 and on
    kRaceLoadMode_PlayerVsRival0 = 5, // inferred from FL_USR_VS_EDD and on: the table for these has no view
    kRaceLoadMode_PlayerVsRival1 = 6,
    kRaceLoadMode_PlayerVsRival2 = 7,
    kRaceLoadMode_PlayerVsRival3 = 8,
    kRaceLoadMode_PlayerVsRival4 = 9,
    kRaceLoadMode_RivalVsPlayer0 = 10, // FL_EDD_VS_USR and on
    kRaceLoadMode_RivalVsPlayer1 = 11,
    kRaceLoadMode_RivalVsPlayer2 = 12,
    kRaceLoadMode_RivalVsPlayer3 = 13,
    kRaceLoadMode_RivalVsPlayer4 = 14,
    kRaceLoadMode_None = 0x10
};

// Descriptive names: how many modes the roster keeps an opening for, the parts of each, the riders beside the player, and the
// banks that all parts can need together.
enum {
    kNumRaceLoadModes = 15,
    kNumRaceLoadParts = 6,
    kNumRaceRivals = 5,
    kMaxRaceAnimBanks = kNumRaceLoadModes * kNumRaceLoadParts
};

enum { kNumRaceVariants = 901 }; // descriptive name: of all records together

// One of the six parts of a race's opening (descriptive name). Size 0x10.
struct tRaceLoadPart {
    /* 0x0 */ tRacePerformer Performer;
    /* 0x4 */ tRaceSequence Sequence;
    /* 0x8 */ tRaceAnimBank AnimBank;
    /* 0xC */ int Sounds[1]; // -1 when there is none
};

// descriptive name
struct tRaceLoadMode {
    /* 0x00 */ tRaceView View;
    /* 0x04 */ tRaceLoadPart Parts[kNumRaceLoadParts];
};

// What tRaceLoadList keeps of a part (descriptive name). Size 0xC.
struct tRaceLoadChoice {
    /* 0x0 */ tRacePerformer Performer;
    /* 0x4 */ tRaceSequence Sequence;
    /* 0x8 */ int Sound; // one of the part's Sounds, -1 when there is none
};

// descriptive name
class tRaceLoadList {
public:
    tRaceLoadList();
    ~tRaceLoadList();
    // Descriptive name: forgets the modes.
    void reset();
    // Descriptive name: takes the parts from the roster and lists the animation banks they need, each once.
    void setup(tRaceRoster* roster);
    // Descriptive name: the animation banks the parts need, and how many.
    int* getAnimBanks(int* count);
    // Descriptive name: sets the mode and lists the sounds of its parts, the earliest first.
    void setMode(int mode);
    // Descriptive name: the sounds of the mode's parts, and how many.
    int* getSounds(int* count);
    // Descriptive name: the name of the mode's view.
    const char* getViewName();
    // Descriptive name: starts the sequence of the mode's part that the rider plays.
    void playSequence(cBoarder* rider, int performer);

    /* 0x000 */ tRaceLoadModeId Mode;
    /* 0x004 */ tRaceLoadChoice Choices[kNumRaceLoadModes][kNumRaceLoadParts]; // descriptive name
    /* 0x43C */ tRaceLoadMode* Modes;
    /* 0x440 */ int Sounds[kNumRaceLoadParts];
    /* 0x458 */ tRaceAnimBank AnimBanks[kMaxRaceAnimBanks];
};

// Descriptive names: the values of a rule that suit every race. "Open" doesn't count, "any" counts as a match.
enum tRaceOpeningRuleValue {
    RULE_RIDER_OPEN = 12,
    RULE_RIDER_ANY = 13,
    RULE_COURSE_OPEN = 13,
    RULE_COURSE_ANY = 14,
    RULE_MODE_OPEN = 10,
    RULE_MODE_ANY = 11,
    RULE_HEAT_OPEN = 3,
    RULE_HEAT_ANY = 4
};

// Descriptive name: What the race must be for a record of the opening to be picked. Size 0xC.
struct tRaceOpeningRule {
    /* 0x0 */ unsigned char Rider;
    /* 0x1 */ unsigned char Course;
    /* 0x2 */ unsigned char Mode;
    /* 0x3 */ unsigned char Heat;
    /* 0x4 */ signed char Others[kNumRaceRivals]; // the riders that must be in the race too, RIDER_COUNT = none
    /* 0x9 */ unsigned int Record : 16; // a tRaceRecord
    /* 0xB */ unsigned int View : 8;
};

// Where the variants of a record are in kRaceVariantSequences, and the riders of its parts (descriptive name). Size
// 0xA.
struct tRaceRecordVariants {
    /* 0x0 */ signed char Riders[kNumRaceLoadParts];
    /* 0x6 */ short First;
    /* 0x8 */ short Count;
};

// Descriptive name: the other riders of a race's opening, RIDER_COUNT where there is none. A struct, for the match.
struct tRaceRivals {
    /* 0x00 */ tRiderId Riders[kNumRaceRivals];
};

// Descriptive name: What picks the records of a race's opening. Size 0xD0.
class cRaceOpening {
public:
    cRaceOpening();
    ~cRaceOpening();
    // Descriptive name: forgets the chosen records, their views and the other riders.
    void reset();
    // Descriptive name: picks the opening's records for a race, before the other riders are known.
    void chooseForRace(int rider, int course, int mode, int heat);
    // Descriptive name: how well a rule fits the race, -1 if it doesn't.
    int getScore(int rider, int course, int mode, int heat, const tRaceOpeningRule* rule);
    // Descriptive name: how well a rule fits the race and its other riders, -1 if it doesn't.
    int getScoreWithRivals(int rider, int course, int mode, int heat, const int* others, int otherCount,
                           const tRaceOpeningRule* rule);
    // Descriptive name: takes over the other riders a rule asks for.
    void takeRivals(const tRaceOpeningRule* rule);
    // Descriptive name: picks one of the rules that fit the race best for a slot, and takes its other riders.
    void chooseRecord(int slot, int count, const tRaceOpeningRule* rules, int rider, int course, int mode, int heat);
    // Descriptive name: the other riders the chosen rules ask for.
    tRaceRivals* getRivals();
    // Descriptive name: picks the opening's records for the riders of the roster and writes them there.
    void chooseForRoster(tRaceRoster* roster);
    // Descriptive name: picks one of the rules that fit the race and its other riders best for a slot.
    void chooseRecordWithRivals(int slot, int count, const tRaceOpeningRule* rules, int rider, int course, int mode,
        int heat, const int* others, int otherCount);
    // Descriptive name: writes the chosen records' views and parts to the roster.
    void setupRoster(tRaceRoster* roster, int variant);

    /* 0x00 */ tRaceRivals Others;
    /* 0x14 */ tRaceRecord Records[kNumRaceLoadModes];
    /* 0x50 */ tRaceView Views[kNumRaceLoadModes];
    /* 0x8C */ int Variants[kNumRaceLoadModes];
    /* 0xC8 */ int Rider;
    /* 0xCC */ char UnknownCC[4];
};
// Descriptive name: Picks the records of a race's opening.
extern cRaceOpening gRaceOpening;

#endif /* MAIN_RACEOPENING_H */
