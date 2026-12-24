#ifndef MAIN_RACEOPENING_H
#define MAIN_RACEOPENING_H

class cBoarder;
class tRaceRoster;

// Descriptive names, both: retail's code shows that these are enums, as setupPlayer and setupComputer load them ahead of
// earlier stores to ints, or ints ahead of earlier stores to them, which our compiler only does if the two types can't
// alias. The constants aren't known; those here only give the range of the values that occur.
// A rider's number, an index into gRiderRecords, which has the names. RIDER_COUNT also stands for none.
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
enum tEntryValue { ENTRY_VALUE_NONE = -1, ENTRY_VALUE_LAST = 0x91 };
// Descriptive names: a record of a race's opening (an index into gRaceRecordVariants), and how the opening is shown.
// Enums rather than ints: retail keeps the roster's ints in registers across the stores of these.
enum tRaceRecord { RACERECORD_NONE = 0x1AD };
enum tRaceView { RACEVIEW_NONE = 0x39 };
// Descriptive names: which opening is shown, who a part of an opening is played by, a key into kRaceSequenceAnims, and
// the animation it gives.
enum tRaceModeId { RACEMODE_NONE = 16 };
enum tRacePerformer { RACEPERFORMER_NONE = 13 };
enum tRaceSequence { RACESEQUENCE_NONE = 0x300 };
enum tRaceAnimation { RACEANIMATION_NONE = 0x1BF };

// One of the six parts of a race's opening (descriptive name). Size 0x10.
struct tRaceLoadPart {
    /* 0x0 */ tRacePerformer Performer;
    /* 0x4 */ tRaceSequence Sequence;
    /* 0x8 */ tRaceAnimation Animation;
    /* 0xC */ int Sounds[1]; // others, -1 when there is none
};

// descriptive name
struct tRaceLoadMode {
    /* 0x00 */ tRaceView View;
    /* 0x04 */ tRaceLoadPart Parts[6];
};

// What tRaceLoadList keeps of a part (descriptive name). Size 0xC.
struct tRaceLoadChoice {
    /* 0x0 */ tRacePerformer Performer;
    /* 0x4 */ tRaceSequence Sequence;
    /* 0x8 */ int Sound; // one of the part's UnknownC, -1 when there is none
};

// descriptive name
class tRaceLoadList {
public:
    tRaceLoadList();
    ~tRaceLoadList();
    // Descriptive name: forgets the modes.
    void reset();
    // Descriptive name: takes the parts from the roster and lists the animations they need, each once.
    void setup(tRaceRoster* roster);
    // Descriptive name: the animations the parts need, and how many.
    int* getAnimations(int* count);
    // Descriptive name: sets the mode and lists the sounds of its parts, the earliest first.
    void setMode(int mode);
    // Descriptive name: the sounds of the mode's parts, and how many.
    int* getSounds(int* count);
    // Descriptive name: the name of the mode's view.
    const char* getViewName();
    // Descriptive name: starts the sequence of the mode's part that the rider plays.
    void playSequence(cBoarder* rider, int animation);

    /* 0x000 */ tRaceModeId Mode;
    /* 0x004 */ tRaceLoadChoice Choices[15][6]; // descriptive name
    /* 0x43C */ tRaceLoadMode* Modes;
    /* 0x440 */ int Sounds[6];
    /* 0x458 */ tRaceAnimation Animations[90];
};

// An entry of the tables at 0x37B390-0x37CD6C: what the race must be for its record to be picked. Size 0xC.
// Descriptive name: What the race must be for a record of the opening to be picked.
struct tRaceOpeningRule {
    /* 0x0 */ unsigned char Rider; // 12 = not checked, 13 = any (counts as a match)
    /* 0x1 */ unsigned char Course; // 13 = not checked, 14 = any
    /* 0x2 */ unsigned char Mode; // 10 = not checked, 11 = any
    /* 0x3 */ unsigned char Heat; // 3 = not checked, 4 = any
    /* 0x4 */ signed char Others[5]; // the riders that must be in the race too, 12 = none
    /* 0x9 */ unsigned int Record : 16; // 0x1AD = none
    /* 0xB */ unsigned int View : 8;
};

// Where the variants of a record are in kRaceVariantSequences, and the riders of its parts (unnamed). Size 0xA.
struct tRaceRecordVariants {
    /* 0x0 */ signed char Riders[6];
    /* 0x6 */ short First;
    /* 0x8 */ short Count;
};

// The other riders of a race's opening, RIDER_COUNT where there is none (descriptive name): retail copies the five as one.
struct tRaceRivals {
    /* 0x00 */ tRiderId Riders[5];
};

// The object at 0x32ECF0 that picks the records of a race's opening. Size 0xD0.
// Descriptive name: What picks the records of a race's opening.
class cRaceOpening {
public:
    cRaceOpening();
    ~cRaceOpening();
    // Descriptive name: forgets the chosen records, their views and the other riders.
    void reset();
    // Descriptive name: picks the opening's records for a race, before the other riders are known..
    void chooseForRace(int rider, int course, int mode, int arg);
    // Descriptive name: how well a rule fits the race, -1 if it doesn't.
    int getScore(int rider, int course, int mode, int arg, const tRaceOpeningRule* rule);
    // Descriptive name: how well a rule fits the race and its other riders, -1 if it doesn't.
    int getScoreWithRivals(int rider, int course, int mode, int arg, const int* others, int count,
                      const tRaceOpeningRule* rule);
    // Descriptive name: takes over the other riders a rule asks for.
    void takeRivals(const tRaceOpeningRule* rule);
    // Descriptive name: picks one of the rules that fit the race best for a slot, and takes its other riders.
    void chooseRecord(int slot, int count, const tRaceOpeningRule* rules, int rider, int course, int mode, int arg);
    // Descriptive name: the other riders the chosen rules ask for.
    tRaceRivals* getRivals();
    // Descriptive name: picks the opening's records for the riders of the roster and writes them there..
    void chooseForRoster(tRaceRoster* roster);
    // Descriptive name: picks one of the rules that fit the race and its other riders best for a slot.
    void chooseRecordWithRivals(int slot, int count, const tRaceOpeningRule* rules, int rider, int course, int mode,
        int arg,
                       const int* others, int otherCount);
    // Descriptive name: writes the chosen records' views and parts to the roster.
    void setupRoster(tRaceRoster* roster, int variant);

    /* 0x00 */ tRaceRivals Others;
    /* 0x14 */ tRaceRecord Records[15];
    /* 0x50 */ tRaceView Views[15];
    /* 0x8C */ int Variants[15];
    /* 0xC8 */ int Rider;
    /* 0xCC */ char UnknownCC[4];
};
// Descriptive name: Picks the records of a race's opening.
extern cRaceOpening gRaceOpening;

#endif /* MAIN_RACEOPENING_H */
