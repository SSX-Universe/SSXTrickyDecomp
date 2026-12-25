#ifndef MAIN_GAMEDATA_H
#define MAIN_GAMEDATA_H

#include "main/raceopening.h"
#include "ai/trickname.h"

// The game-data table at gGameData (unnamed; the code that works on it is `main/gamedata`): the riders
// of the race (roster), four player slots, the BXrand seed and what the front end shows about them. Only what
// decompiled code uses is declared.

// Descriptive names: the players' slots of cGameData, and the most riders a race has.
enum {
    kNumPlayerSlots = 4,
    kMaxRiders = 6
};

// Descriptive names: how a rider gets on with another one of the race (cAggressionManager's tAggressionRelation).
struct tOpinion {
    /* 0x0 */ signed char Anger; // 0 to 100
    /* 0x1 */ unsigned char MaxAnger;
    /* 0x2 */ unsigned int AngerLimit : 8;
    /* 0x3 */ unsigned char Relation; // a tRelation
};

// The three kinds of board. The names are those of EA's texts for them (kCharBoardBX, ..Freestyle, ..Alpine).
enum tBoardKind {
    kBoard_BX = 0,
    kBoard_Freestyle = 1,
    kBoard_Alpine = 2,
};

// The indices of tRosterEntry::Stats. Acceleration, Braking, Collision, Edging, Landing, Speed, Spin and Trick are SSX
// 3's words (cBEStatInterface's getters, which the same functions call); the others are descriptive. Nothing uses 1 and
// 14. kStatAttributes makes the four stats the player sees of them. Each is 0 to 255, and the code that uses one turns
// it into a factor: ability * range / 255 + the least.
enum tRiderAbility {
    kAbility_Acceleration = 0, // the pull to a surface's own speed, and less friction
    kAbility_AirAdjust = 2, // how fast the rider shifts in the air
    kAbility_Braking = 3, // the friction of the brake
    kAbility_Collision = 4, // the mass and the force of a punch
    kAbility_Edging = 5, // how hard an edge digs in
    kAbility_GrabSpeed = 6, // how fast the hand gets to the board
    kAbility_GateStart = 7, // the rocking in the gate and the start from it
    kAbility_Landing = 8, // how steep a landing may be
    kAbility_JumpPop = 9, // how high a jump goes
    kAbility_Prewind = 10, // how fast the prewind goes
    kAbility_Speed = 11, // less friction at high speed
    kAbility_Spin = 12, // how fast spins and flips are
    kAbility_BoostKeep = 13, // how slowly the boost runs out
    kAbility_Trick = 15, // the boost a trick earns; how often a computer rider does one
    kNumAbilities = 16
};

// An entry of the roster: 0x84 bytes at 0x27E0.
// Descriptive name: One rider of the race as they were set up.
class tRosterEntry {
public:
    // Descriptive name: the rider the entry is for. coolRoster and coolRosterFirstRace don't match with the member.
    tRiderId getRider() const { return Rider; }

    /* 0x00 */ int Index; // descriptive name: its place in the roster, -1 when unused
    /* 0x04 */ char Name[0xA]; // descriptive name
    // Descriptive name: the rider's sixteen abilities, 0 to 255.
    /* 0x0E */ unsigned char Stats[kNumAbilities];
    // Descriptive name: The rider's weight, from which getMass works out the mass.
    /* 0x1E */ unsigned char Weight;
    /* 0x1F */ char Unknown1F;
    // Descriptive name: what the rider thinks of each of the riders at the start.
    /* 0x20 */ tOpinion Opinions[kMaxRiders];
    // Descriptive name: Which rider it is.
    /* 0x38 */ tRiderId Rider;
    /* 0x3C */ tRiderId AnimRider;
    // Descriptive name: rides with the right foot in front, so starts with IsRidingFakie set.
    /* 0x40 */ bool IsGoofy;
    // Descriptive name: The kind of the rider's board.
    /* 0x44 */ tBoardKind BoardKind;
    // Which of its files each of these is loaded from.
    /* 0x48 */ tEntryValue BoardTexture;
    /* 0x4C */ tEntryValue SuitTexture;
    /* 0x50 */ tEntryValue BodyModel;
    /* 0x54 */ tEntryValue HeadTexture;
    /* 0x58 */ tEntryValue HeadModel;
    // Descriptive name: which of the sets of trick inputs in kTrickInputs the rider uses.
    /* 0x5C */ tEntryValue TrickSet;
    // Descriptive name: The scale the rider's model and spheres are drawn and tested with.
    /* 0x60 */ float Scale;
    // Descriptive name: The number of the rider's voice for the speech.
    /* 0x64 */ unsigned char Speaker;
    // Descriptive name: The id of the player's slot, negative for a computer rider.
    /* 0x65 */ signed char SlotId;
    /* 0x66 */ signed char Unknown66; // this and the next are always -1; only func_0011CAC0 of cBoarder asks for it
    /* 0x67 */ signed char Unknown67;
    /* 0x68 */ signed char Slot; // descriptive name: the number of the player's slot, -1 for none
    /* 0x69 */ char Unknown69[3];
    // Descriptive name: the number of the button map file the player's pad is set up from.
    /* 0x6C */ int PadConfig;
    // Descriptive name: What the boost power bar holds at the start of the race.
    /* 0x70 */ float StartBoost;
    // Descriptive name: the player's rank, 0 to 9. getTrickGrade picks its thresholds by it.
    /* 0x74 */ int Rank;
    /* 0x78 */ bool WalksWithoutBoard;
    /* 0x7C */ bool Unknown7C; // copied from D_003352A8, which nothing sets; nothing reads it
    /* 0x80 */ tEntryValue CheatCharacter;
};

// Descriptive name: how many stats the player sees of a rider, each an average of some of the abilities.
enum { kNumStats = 4 };

// An entry of the table at 0x331EA8 (0x38 bytes).
// Descriptive name: A rider's fixed data: name, abilities and weight.
class tRiderRecord {
public:
    /* 0x00 */ tRiderId Rider;
    /* 0x04 */ const char* Name; // the rider's name
    /* 0x08 */ const char* Prefix;
    /* 0x0C */ unsigned char Stats[kNumAbilities]; // averaged into the four stats (averageStats)
    /* 0x1C */ unsigned char StatScale[kNumStats];
    /* 0x20 */ unsigned char Weight;
    /* 0x21 */ char Unknown21[3];
    /* 0x24 */ float Scale;
    /* 0x28 */ bool IsGoofy;
    /* 0x2C */ int TrickSet;
    /* 0x30 */ tEntryValue Unknown30; // the number of the rider up to Elise, 7 for all after her; copied to tRiderSetup
    /* 0x34 */ unsigned char Speaker;
    /* 0x35 */ char Unknown35[3];
};

// Descriptive name: the rider, outfit and board that a player chose. resetRecord doesn't match if all members are ints.
class tRiderSetup {
public:
    /* 0x00 */ tRiderId Rider;
    /* 0x04 */ bool IsGoofy;
    /* 0x08 */ tEntryValue Unknown08; // from the member at 0x30 of the rider's record
    /* 0x0C */ int Outfit;
    /* 0x10 */ int Board;
};

// Descriptive name: One line of a course's table of records.
class tRecordEntry {
public:
    // Descriptive name: the name of the player who holds the record.
    /* 0x00 */ char Name[0xC];
    // Descriptive name: the rider the record was made with.
    /* 0x0C */ int Rider;
    // Descriptive name: The record itself: a time or a number of points.
    /* 0x10 */ int Value;
};
// Descriptive name: A course's table of five records of one kind.
class tRecordTable {
public:
    // Descriptive name: sets up a course's table of bests with random riders and no values.
    void init(int highestIsBest, bool areTimes, int count);

    /* 0x00 */ tRecordEntry Entries[5];
    /* 0x64 */ int Count;
    /* 0x68 */ int HighestIsBest;
    /* 0x6C */ bool AreTimes; // the values are times
};
// Descriptive name: A course's three tables of records.
class tCourseRecords {
public:
    /* 0x00 */ tRecordTable Race;
    /* 0x70 */ tRecordTable Showoff;
    /* 0xE0 */ tRecordTable TimedRace;
};

// Descriptive name: what a rider has won and opened on a course. Bitfields: resetProgress doesn't match without them.
class tCourseProgress {
public:
    /* 0x0 */ unsigned int ShowoffMedal : 8;
    /* 0x1 */ unsigned int RaceMedal : 8;
    // Flags of a byte each: isCourseOpen returns them as a bool without comparing them with 0.
    /* 0x2 */ bool IsRaceOpen : 8;
    /* 0x3 */ bool IsShowoffOpen : 8;
};

// descriptive name
struct tRivalProgress {
    /* 0x00 */ int PointsWon;
    /* 0x04 */ int Anger; // descriptive name: how angry the rider is at the player
};


// Descriptive name: a track, an index into gVenueRecords. An enum: resetOptions stores the bests' tracks and the ints
// around them in another order than for ints.
enum tCourseId { COURSE_NONE = 13 }; // one more than the last course

// Descriptive name: a best value and the track it was made on (updateRiderRecords keeps them).
struct tRiderBest {
    /* 0x00 */ int Value;
    /* 0x04 */ tCourseId Track;
};

// Descriptive name: the same for a time.
struct tRiderBestTime {
    /* 0x00 */ float Value; // in seconds
    /* 0x04 */ tCourseId Track;
};

// Descriptive names, after the labels of the three times in the rider profile.
enum tLongestTime {
    kLongestTime_Air = 0,
    kLongestTime_Grab = 1,
    kLongestTime_Rail = 2
};

// Descriptive name: the bests of a rider, as the rider profile's fourth page shows them
// (cFE3DStateRiderProfile::createBestsPage copies all 0x9C bytes). The comments are the ids of the labels there.
struct tRiderBests {
    /* 0x00 */ tRiderBest MostFrags;
    /* 0x08 */ tRiderBest MostWipeouts;
    /* 0x10 */ tRiderBest MostTricks;
    /* 0x18 */ tRiderBest MostUberTricks;
    /* 0x20 */ tRiderBestTime LongestTimes[3]; // tLongestTime
    /* 0x38 */ unsigned int TimesRidden[13]; // by track; the largest is the favourite (0xC67)
    /* 0x6C */ tRiderBest MostTricksAtLevel[6]; // 0xC68 to 0xC6C, 0xDB2
};

// Descriptive names: what an array by tVenue holds, the pages of a trick book, and the boards and outfits of a rider.
enum { kNumCourses = 13, kNumTrickBookPages = 6, kNumBoards = 12, kNumOutfits = 7 };

// Descriptive names: the points of the world circuit, race and showoff together, that each rank needs. 0 is the highest.
enum tRankPoints {
    kRankPoints_0 = 240,
    kRankPoints_1 = 200,
    kRankPoints_2 = 160,
    kRankPoints_3 = 120,
    kRankPoints_4 = 90,
    kRankPoints_5 = 60,
    kRankPoints_6 = 35,
    kRankPoints_7 = 20,
    kRankPoints_8 = 5,
    kRankPoints_9 = 0,
};

// Descriptive names: the outfit that the highest rank opens, and the board that the whole trick book opens.
enum { kTopRankOutfit = 6, kTrickBookBoard = 11 };

// Descriptive name: the trick book of a rider: 30 tricks on six pages of five. Each complete page opens something.
class tTrickBook {
public:
    // Descriptive name: whether a trick of the book is done.
    int isDone(int trick);
    // Descriptive name: whether every trick of a page is done.
    int isPageComplete(int page);
    // Descriptive name: how many tricks of a page are done.
    int countDoneOnPage(int page);
    // Descriptive name: the first page that isn't complete.
    int countCompletePages();
    // Descriptive name: the first trick that isn't done, -1 if all are.
    int getFirstNotDone();

    /* 0x0 */ int Rider;
    /* 0x4 */ int Unknown04; // a bit for each trick, too: isDone tests both
    /* 0x8 */ int Done; // a bit for each trick
    /* 0xC */ int IsComplete; // set once the prize for the whole book has been given
};

// What a slot's pointer at 0x18 leads to.
// Descriptive name: What has been won and unlocked with a rider.
class tRiderProgress {
public:
    /* 0x00 */ int ScaledPoints;
    /* 0x04 */ int RacePoints;
    /* 0x08 */ int ShowoffPoints;
    /* 0x0C */ unsigned char ScaledStats[kNumStats];
    /* 0x10 */ unsigned char Stats[kNumStats];
    /* 0x14 */ tTrickBook TrickBook;
    /* 0x24 */ tCourseProgress Courses[kNumCourses];
    /* 0x58 */ int OpenBoards;
    /* 0x5C */ int OpenOutfits;
    // Descriptive name: The rider's best results.
    /* 0x60 */ tRiderBests Bests;
    /* 0xFC */ int BestRaceTimes[kNumCourses]; // by track
    /* 0x130 */ int BestShowoffScores[kNumCourses]; // by track
    /* 0x164 */ tRivalProgress Rivals[12];
};

// Descriptive name: what the player sets in the options menus: sound, pads, display and language. SSX 3 keeps the same
// settings in a struct of their own too (tBEOptionDB). cGame::Init makes its address and reads the vibration from it.
// Size 0x6C.
struct tGameSettings {
    // Descriptive name: The volume of all sound.
    /* 0x00 */ float MasterVolume;
    // Descriptive name: The volume of the music.
    /* 0x04 */ float MusicVolume;
    // Descriptive name: The volume of the announcer.
    /* 0x08 */ float PAVolume;
    // Descriptive name: How much the announcer talks (the option "MC verbosity").
    /* 0x0C */ float SpeechAmount;
    // SSX 3 name (iCharVolume): The volume of the characters' speech.
    /* 0x10 */ float CharVolume;
    // SSX 3 name (iSFXVolume): The volume of the sound effects.
    /* 0x14 */ float SFXVolume;
    // SSX 3 name (iSoundMode): The sound mode the audio is set to.
    /* 0x18 */ int SoundMode; // 0: sounds aren't placed around the listener
    // SSX 3 name (iUseArcadeSFX): Whether the arcade sounds are on.
    /* 0x1C */ int UseArcadeSFX;
    // Descriptive name: Whether the first player's pad vibrates.
    /* 0x20 */ int Player1Vibration;
    // Descriptive name: Whether the second player's pad vibrates.
    /* 0x24 */ int Player2Vibration;
    // Descriptive name: Whether speeds are shown in miles an hour.
    /* 0x28 */ int UseMph;
    // Descriptive name: The television format the picture is shown in.
    /* 0x2C */ int DisplayFormat;
    /* 0x30 */ int SplitMode;
    // Descriptive name: the number of the button map file of each player.
    /* 0x34 */ int PadConfigs[4];
    /* 0x44 */ int Unknown1694; // this and the next are 0 in new settings; nothing reads them
    /* 0x48 */ int Unknown1698;
    /* 0x4C */ int AutoLoad;
    // Descriptive name: the number of the camera each view uses.
    /* 0x50 */ int Cameras[2];
    /* 0x58 */ int HUDDetail;
    // SSX 3 name (iBrightness): The brightness the player set, less a half.
    /* 0x5C */ float Brightness; // the filter brightness less 0.5
    /* 0x60 */ int MaxBoarders;
    // Descriptive name: Whether the replay offers all its controls, such as marking highlights.
    /* 0x64 */ int FullReplayControls;
    // SSX 3 name (iLanguage): The language the player chose.
    /* 0x68 */ int Language; // the language
};

// Descriptive name: the size of a replay's file.
enum { kReplayFileSize = 0x80000 };

// Descriptive name: the same number as the version in a replay's header (kReplaySaveVersion).
enum { kOptionsSaveVersion = 0x12300003 };

// Descriptive name: the options and the progress that are saved (0x27D4 bytes, up to the roster). The options screen reads them
// through widgets.
class tGameOptions {
public:
    // Descriptive name: The courses that are open, one bit each.
    /* 0x0000 */ int OpenCourses;
    // Descriptive name: The riders that are open, one bit each.
    /* 0x0004 */ int OpenRiders;
    /* 0x0008 */ tRiderSetup Records[12];
    // Descriptive name: What has been won and unlocked with each rider.
    /* 0x00F8 */ tRiderProgress RiderProgress[12];
    /* 0x1628 */ char PlayerNames[kNumPlayerSlots][10];
    // Descriptive name: The settings of the options menus.
    /* 0x1650 */ tGameSettings Settings;
    // Descriptive name: the records of each course, three tables for each.
    /* 0x16BC */ tCourseRecords CourseRecords[kNumCourses];
    // Descriptive name: the checksum of the saved options, taken with this word zero.
    /* 0x27CC */ int Checksum;
    /* 0x27D0 */ int SaveVersion; // descriptive name: kOptionsSaveVersion once saved; nothing reads it
};

class tRaceRoster;
class tPlayerSlot;
struct tRaceResults;

// The base class of cGameData and cWorldCircuit (unnamed): the constructors of both call its constructor on
// themselves first, and their destructors end with its. It has no members; its constructor fills the shared tables.
class cRosterFiller {
public:
    cRosterFiller();
    ~cRosterFiller();
    // Descriptive name: fills a roster entry for a player.
    void setupPlayer(tPlayerSlot* slot, tRosterEntry* entry);
    // Descriptive name: fills a roster entry for a rider of the computer, with a random outfit and board.
    void setupComputer(tRiderRecord* record, tRivalProgress* rival, tRosterEntry* entry);
    // Descriptive name: makes the four shown stats, each the average of some of the rider's values.
    void averageStats(unsigned char* out, const unsigned char* values);
    // Descriptive name: the texture file of a rider's board.
    tEntryValue getBoardTextureId(int rider, int board);
    // Descriptive name: the suit and boot texture files of a rider's outfit.
    tEntryValue getSuitTextureId(int rider, int outfit);
    // Descriptive name: the body model file of a rider's outfit.
    tEntryValue getBodyModelId(int rider, int outfit);
    // Descriptive name: the head texture files of a rider's outfit.
    tEntryValue getHeadTextureId(int rider, int outfit);
    // Descriptive name: the head model file of a rider's outfit.
    tEntryValue getHeadModelId(int rider, int outfit);
};

// The heats of a circuit race, after the game's titles for them (kOvNextRaceQuarterFinal and on).
enum tHeat {
    kHeat_QuarterFinal = 0,
    kHeat_SemiFinal = 1,
    kHeat_Final = 2,
    kHeat_None = 3 // a single event
};

// Inferred: the bits of cGameData's member at 0x3260, named by value. An enum: cFE3D::Init doesn't match with an int.
enum tNextScreen {
    NEXT_NONE,
    NEXT_INTRO = 0x1,
    NEXT_FRONT_END = 0x2,
    NEXT_RACE = 0x4,
    NEXT_UNKNOWN_8 = 0x8,
    NEXT_RIDER_SETUP = 0x10,
    NEXT_VIDEO = 0x20
};

class cWorldCircuit : public cRosterFiller {
public:
    cWorldCircuit();
    ~cWorldCircuit();
    // Descriptive name: points at the player's slot, the options, the roster and the results.
    void init(tPlayerSlot* slot);
    // Descriptive name: goes back to the first heat.
    void resetRivalRace();
    // Descriptive name: goes back to the first heat, as resetRivalRace.
    void restartHeats();
    // Descriptive name: writes the kept relations to the player's save slot.
    void saveRelations();
    // Descriptive name: goes to the next heat when the player got through, otherwise back to the first.
    tNextScreen nextRace();
    // Descriptive name: empty; nextRace calls it after an event of the showoff circuit.
    void onNextShowoff();
    // Descriptive name: whether the player got into the next heat. The place decides the boost they start it with.
    bool checkQualified();
    // Descriptive name: adds the points of a medal to all rivals, whose stats rise with them.
    void addRivalPoints(int amount);
    // Descriptive name: sets the roster up for a race, with rivals for the heat.
    void setupRace();
    // Descriptive name: whether the course is the last one of its kind of race.
    bool isLastCourse();
    // Descriptive name: whether the last race opened the course Untracked.
    bool hasOpenedUntracked();
    // Descriptive name: whether the last showoff opened the course Pipedream.
    bool hasOpenedPipedream();
    // Descriptive name: clears the values and sets up the race or the showoff by the mode.
    void setup();
    // Descriptive name: works out the medal and its points, and gives the prizes.
    void endRace();
    // Descriptive name: fills in how each rider of the roster gets on with the others, with the values kept from the
    // last heat.
    void setupRelations(int count, tRosterEntry* entries, tPlayerSlot* slots);
    // Descriptive name: gives the prizes for a medal, for the points before and after the race, and for what is
    // complete now.
    void addPrizes(int oldPoints, int newPoints, int medal);
    void givePrizes(int oldPoints, int newPoints, int medal); // descriptive name
    // Descriptive name: fills a roster entry: the player's own or a rival's.
    void setupEntry(int index, int rider);
    // Descriptive name: sets the roster up for a showoff, with the player alone.
    void setupShowoff();

    /* 0x04 */ tGameOptions* Options; // descriptive name
    /* 0x08 */ tRaceRoster* Roster;
    /* 0x0C */ tRaceResults* Results; // descriptive name
    /* 0x10 */ tPlayerSlot* Slot;
    /* 0x14 */ tHeat Heat; // descriptive name
    /* 0x18 */ float StartBoost;
    /* 0x1C */ int RivalAnger[12];
};

// Descriptive names: the venues, after the records of gVenueRecords they index. An enum: onShow of cSelectNextVenueOverlay
// needs a type of its own for the match.
enum tVenue {
    kVenueNone = -1,
    kVenueGaribaldi = 0,
    kVenueSnowdream = 1,
    kVenueElysiumAlps = 2,
    kVenueMesablanca = 3,
    kVenueMerquryCity = 4,
    kVenueAlohaIceJam = 5,
    kVenuePipedream = 6,
    kVenueUntracked = 7,
    kVenueTokyoMegaplex = 8,
    kVenueBigAirDome = 9,
    kVenueTrickTutorial = 10,
    kVenueAlaska = 11,
    kVenueFe = 12
};

// The game's modes. The names are from the game's own table, kGameModeNames (fe/fe3dstate.cpp), only their spelling is
// ours. Nothing in the game reads the table, but what the code does for each mode fits its name there, such as the
// pictures of getModePictureName. An enum for the same reason as tVenue; the enum's own name is descriptive.
enum tGameMode {
    kGameModePracticeKnockdown = 0,
    kGameModePracticeFreeride = 1,
    kGameModePracticeRace = 2,
    kGameModePracticeShowoff = 3,
    kGameModeCircuitRace = 4,
    kGameModeCircuitShowoff = 5,
    kGameModeLesson = 6,
    kGameModePracticeTimedRace = 7,
    kGameModeDemo = 8,
    kGameModeTest = 9
};

// Descriptive names, after EA's texts for the three entries (kFEHelp_Easy and on).
enum tDifficulty {
    kDifficultyEasy = 0,
    kDifficultyMedium = 1,
    kDifficultyHard = 2,
};

// Descriptive name: the race's riders, course and mode.
class tRaceRoster {
public:
    // Descriptive names.
    int getCourse() const { return Course; }
    int getMode() const { return Mode; }
    // Descriptive name. With the member in its place, cBoarder::resetToPath doesn't match.
    int getCount() const { return Count; }

    /* 0x000 */ int Count; // the number of entries
    /* 0x004 */ tRosterEntry Entries[kMaxRiders];
    // Descriptive name: the course the event is on, an index into gVenueRecords.
    /* 0x31C */ tVenue Course;
    // Descriptive name: the game mode.
    /* 0x320 */ tGameMode Mode;
    // Descriptive name: A seed for the random numbers, chosen when the race is set up.
    /* 0x324 */ int RandomSeed;
    /* 0x328 */ int AIRandomSeed; // another
    // Descriptive name: The first time in the course's records when the race is loaded, which the race's times are
    // compared with.
    /* 0x32C */ int TimeToBeat;
    /* 0x330 */ int HeatAndCourse; // the tHeat in the low 16 bits, the place of the course in the circuit in the high ones
    // Descriptive name: the checksum of the roster, taken with this word zero.
    /* 0x334 */ int Checksum;
    // Descriptive name: the difficulty chosen for a race, 0 to 2.
    /* 0x338 */ int Difficulty;
    /* 0x33C */ tRaceLoadMode Modes[15];
    /* 0x918 */ int OpeningEntry; // an index into Entries, -1 for none
    /* 0x91C */ int Unknown91C; // set to 0 when the race opening is chosen; nothing reads it
};

// One of the four slots at 0x30FC (0x44 bytes each).
// Descriptive name: What a player has set up.
class tPlayerSlot {
public:
    /* 0x00 */ char Id; // -1: the slot is free
    /* 0x01 */ char Unknown01[3];
    // Descriptive name: The number of the button map file of the player's pad.
    /* 0x04 */ int PadConfig;
    /* 0x08 */ int LastId;
    /* 0x0C */ char* Name; // descriptive name
    /* 0x10 */ int NewTricks;
    // Descriptive name: The chosen rider's outfit, board and tricks.
    /* 0x14 */ tRiderSetup* Info;
    // Descriptive name: What has been won and unlocked with the chosen rider.
    /* 0x18 */ tRiderProgress* Progress;
    /* 0x1C */ tRiderSetup Setup;
    /* 0x30 */ tRiderSetup LastSetup;
};

// descriptive name
struct tBoardInfo {
    /* 0x00 */ const char* Name; // the board's name
    /* 0x04 */ int Index; // its index among the rider's boards
    /* 0x08 */ tBoardKind Kind; // which of the three tables of kTrickInputs the board uses
    /* 0x0C */ int PointsToOpen;
    /* 0x10 */ unsigned char Bonuses[kNumStats]; // for each stat
};

// descriptive name
struct tRiderStat {
    /* 0x00 */ int Min;
    /* 0x04 */ int Current;
    /* 0x08 */ int BoardBonus;
    /* 0x0C */ int Total;
};

// Descriptive name: One record per rider, indexed by the rider's number.
extern tRiderRecord gRiderRecords[];
// Descriptive name: The board records, by rider and board ([][12]).
extern tBoardInfo gBoardInfo[][kNumBoards];

// Two accessors for the tables above; that the original had them is an inference. Some uses only match through them, others only
// with plain indexing.
// Descriptive name: a rider's record.
inline const tRiderRecord& riderRecord(int rider)
{
    return gRiderRecords[rider];
}

// Descriptive name: the record of one of a rider's boards.
inline const tBoardInfo& riderBoard(int rider, int board)
{
    return gBoardInfo[rider][board];
}

// Descriptive name: Set by the cheat that gives full attributes.
extern int gCheatMaxAttrib;
// Descriptive name: Set by the cheat that unlocks everything.
extern int gCheatUnlockAll;
int MEM_checksum(const void* data, int size); // a checksum of the bytes
// Descriptive name: how many tricks a page of the book has: five.
int getPageSize(int page);
// Descriptive name: which page of the book a trick is on.
int getPage(int trick);
// Descriptive name: the first trick of a page of the book.
int getFirstOfPage(int page);

// Descriptive names: what a rider is to one of the players, as a rider's result keeps it; 3 is the player's own record. An
// enum: cAI::rankRiders doesn't match with an int.
enum tResultRelation { RESULT_RELATION_NEUTRAL, RESULT_RELATION_FRIEND, RESULT_RELATION_RIVAL, RESULT_RELATION_SELF };

// One of the six records in the table's results. Size 0xBC.
// Descriptive name: What one rider did in the race.
struct tRiderResult {
    /* 0x00 */ int SpinDegs; // shown divided by 180
    /* 0x04 */ int FlipDegs; // shown divided by 360
    /* 0x08 */ int NumGrabs;
    /* 0x0C */ int NumRails;
    /* 0x10 */ int NumTricksLanded;
    /* 0x14 */ int NumUberTricks;
    /* 0x18 */ int NumResets;
    /* 0x1C */ int NumWipeouts;
    /* 0x20 */ char Unknown20[0x28];
    /* 0x48 */ int NumFrags;
    /* 0x4C */ char Unknown4C[4];
    /* 0x50 */ float AirTime; // times in seconds, up to BiggestRailTime
    /* 0x54 */ float GrabTime;
    /* 0x58 */ float RailTime;
    /* 0x5C */ float BiggestAirTime;
    /* 0x60 */ float BiggestGrabTime;
    /* 0x64 */ float BiggestRailTime;
    /* 0x68 */ float SumSpeedKmh; // divided by SumTick it is the average speed in km/h
    /* 0x6C */ float SumTick;
    /* 0x70 */ char Unknown70[4];
    /* 0x74 */ tTrickNameDef BestTrick; // the trick the results show
    /* 0x7C */ int TotalPoints; // the score
    /* 0x80 */ char Unknown80[4];
    /* 0x84 */ int TricksAtLevel[6];
    /* 0x9C */ tResultRelation Relations[2]; // one per player
    /* 0xA4 */ int AngerBefore[2]; // per player
    /* 0xAC */ int AngerAfter[2];
    /* 0xB4 */ int AttackPoints[2]; // one per player
};

// The results of a race at 0x3264 of the table. Size 0x498.
// Descriptive name: The results of a race.
struct tRaceResults {
    // Descriptive name: a rider's record.
    tRiderResult* getRecord(int index) { return &Records[index]; }

    // Descriptive name: the roster entries of the riders by their place in the race, the winner's first.
    /* 0x00 */ int Order[kMaxRiders];
    /* 0x18 */ int FinishTimes[kMaxRiders]; // of each roster entry, in hundredths of a second
    // Descriptive name: What each rider did in the race.
    /* 0x30 */ tRiderResult Records[kMaxRiders];
};

// Descriptive name: keeps how each rider feels about the player at the end of a race.
void keepRelations(cWorldCircuit* circuit, int count, tRosterEntry* entries);

// Descriptive name: The game's options, players, roster and results.
class cGameData : public cRosterFiller {
public:
    cGameData();
    ~cGameData();
    // Descriptive name: forgets which things are new for every player.
    void clearAllNew();
    // Descriptive name: copies the sound's volumes and speaker mode into the options.
    int takeSoundOptions();
    // Descriptive name: makes the roster for the race, and keeps the players' slots as they are now.
    void setupRoster();
    // Descriptive name: changes the player's name, also in the roster, and returns the stored one.
    char* setPlayerName(int id, const char* name);
    // Descriptive name: fills the roster with the first player alone.
    void setupSingle();
    // Descriptive name: copies each rider's record from the slot of the first player who uses the rider to the saved
    // ones.
    void saveRecords();
    // Descriptive name: chooses what comes after the race: the next heat or the front end.
    void chooseNextScreen();
    // Descriptive name: the slot a player is in, or -1.
    int findSlot(int id);
    // Descriptive name: makes the aggression manager and gives everything that is saved its starting values.
    void init();
    // Descriptive name: gives everything that is saved its starting values.
    void resetOptions();
    // Descriptive name: whether a video is to be shown before the next screen.
    int hasVideo();
    // Descriptive name: whether a rider can be chosen.
    int isRiderOpen(int rider);
    // Descriptive name: goes back to the first heat.
    void resetRivalRace();
    // Descriptive name: whether the course is the last one of its kind of race.
    int isLastCourse();
    // Descriptive name: whether the last race opened the course Untracked.
    int hasOpenedUntracked();
    // Descriptive name: whether the last showoff opened the course Pipedream.
    int hasOpenedPipedream();
    // Descriptive name: whether a player is in the slot.
    int isSlotUsed(int index);
    // Descriptive name: the heat of the race (a tHeat).
    unsigned short getHeat();
    // Descriptive name: the roster. Some functions only match through this.
    tRaceRoster* getRoster() { return &Roster; }
    // Descriptive name: the results. Written in place, setShowoffStats of cRaceResultsOverlay doesn't match.
    tRaceResults* getResults() { return &Results; }
    // Descriptive name: names the four players by number, in the game's language.
    void resetPlayerNames();
    // Descriptive name: ends a race: enters the players' riders in the course's tables of bests.
    void endRace();
    // Descriptive name: keeps a time of a rider on a course if it is the best.
    void addRaceTime(int rider, int course, int time);
    // Descriptive name: keeps a score of a rider on a course if it is the best.
    void addShowoffScore(int rider, int course, int score);
    // Descriptive name: only calls setupRoster. No caller found.
    void setupRosterOnly();
    // Descriptive name: returns the address of a slot's id.
    char* getSlotIdPointer(int index);
    // Descriptive name: sets which player is in a slot.
    void setSlotId(int index, int id);
    // Descriptive name: the player's rider.
    int getRiderId(int id);
    // Descriptive name: empties a player's slot.
    void clearSlot(int index);
    // Descriptive name: puts a player with a rider in a slot.
    void setupSlot(int slot, int id, int rider);
    // Descriptive name: the player's medal for a course in a race or a showoff, 3 for none.
    int getMedal(int mode, int course);
    // Descriptive name: how many players have a rider.
    int countPlayers();
    // Descriptive name: loads the replay from the file that was read, and frees the file.
    void loadReplay();
    // Descriptive name: counts how often a rider has ridden a course.
    void countRide(int rider, int course);
    // Descriptive name: whether the event is one of its own: no lesson and no part of the world circuit.
    int isSingleEvent();
    // Descriptive name: whether the player's rider has a board.
    int hasBoard(int id, int board);
    // Descriptive name: whether a player has an outfit, as hasBoard tells for a board.
    int hasOutfit(int id, int outfit);
    // Descriptive name: whether the present course can be chosen in a race or a showoff.
    int isThisCourseOpen(int mode);
    // Descriptive name: whether the present mode never uses a course.
    int isCourseExcluded(int course);
    // Descriptive name: whether a course can be chosen in a mode.
    bool isCourseOpen(int mode, int course);
    // Descriptive name: one of a course's three tables of bests.
    tRecordTable* getRecords(int list, int course); // tRecordList
    // Descriptive name: fills the roster for a timed race: the players' riders with full boost.
    void setupTimedRace();
    // Descriptive name: fills the roster with the players' riders alone.
    void setupVersus();
    // Descriptive name: the roster entry of the player in a slot, or -1.
    int findEntry(int index);
    // Descriptive name: whether the player's rider wears the seventh outfit, the prize for the highest rank.
    bool hasLastOutfit(int id);
    // Descriptive name: forgets what the player has just earned.
    void clearNew(int id);
    // Descriptive name: fills the roster for a race: the players' riders, their rivals and others, in a random order.
    void setupRace();
    // Descriptive name: how many tricks of the trick book the player has just learnt.
    int countNew(int id);
    // Descriptive name: takes memory for a replay file that is to be read.
    void allocReplayFile();
    // Descriptive name: frees the replay file that was read.
    void freeReplayFile();
    // Descriptive name: the rider the player had when the roster was last made, -1 for another player and 12 for none.
    int getLastRider(int id);
    // Descriptive name: sets the file of the video that is shown next.
    void setVideoPath(const char* name);
    // Descriptive name: the trick book of the player's rider.
    tTrickBook* getTrickBook(int id);
    // Descriptive name: the tricks of the book that the player has just done, one bit each.
    int* getNewTricks(int id);
    // Descriptive name: the saved progress of the player's rider.
    tRiderProgress* getProgress(int id);
    // Descriptive name: how many stat points the player has left.
    int getPoints(int id);
    // Descriptive name: the player's name.
    char* getPlayerName(int id);
    // Descriptive name: the outfit of a player's rider.
    int getOutfit(int id);
    // Descriptive name: the player's board.
    int getBoard(int id);
    int func_00164EC0(int id); // gets Unknown08 of the player's setup; nothing calls it
    // Descriptive name: whether the player's rider stands goofy.
    bool isGoofy(int id);
    // Descriptive name: sets the outfit of a player's rider.
    void setOutfit(int id, int outfit);
    // Descriptive name: sets the board of a player's rider.
    void setBoard(int id, int board);
    void func_00164EF8(int id, int value); // sets Unknown08 of the player's setup; nothing calls it
    // Descriptive name: sets whether the player's rider stands goofy.
    void setGoofy(int id, bool value);
    // Descriptive name: the texture file of the board that a player chose.
    int getSlotBoardTextureId(int id);
    // Descriptive name: the suit texture files of the outfit that a player chose.
    int getSlotSuitTextureId(int id);
    // Descriptive name: the body model file of the outfit that a player chose.
    int getSlotBodyModelId(int id);
    // Descriptive name: the head texture files of the outfit that a player chose.
    int getSlotHeadTextureId(int id);
    // Descriptive name: the head model file of the outfit that a player chose.
    int getSlotHeadModelId(int id);
    // Descriptive name: the texture file of another board of a player's rider.
    int getSlotBoardTextureId(int id, int board);
    // Descriptive name: the suit texture files of another outfit of a player's rider.
    int getSlotSuitTextureId(int id, int outfit);
    // Descriptive name: the body model file of another outfit of a player's rider.
    int getSlotBodyModelId(int id, int outfit);
    // Descriptive name: the head texture files of another outfit of a player's rider.
    int getSlotHeadTextureId(int id, int outfit);
    // Descriptive name: the head model file of another outfit of a player's rider.
    int getSlotHeadModelId(int id, int outfit);
    // Descriptive name: the text for how difficult a course is.
    const unsigned short* getDifficultyText(int course);
    // Descriptive name: the text for where a course is.
    const unsigned short* getLocationText(int course);
    // Descriptive name: the text for how far down a course goes.
    const unsigned short* getVerticalDropText(int course);
    // Descriptive name: the text for how long a course is.
    const unsigned short* getLengthText(int course);
    // Descriptive name: the text id of a course's name.
    int getTrackNameId(int course);
    // Descriptive name: where a course is on the map of the loading screen, across, as a part of its width.
    float getMapX(int course);
    // Descriptive name: where a course is on the map of the loading screen, down, as a part of its height.
    float getMapY(int course);
    // Descriptive name: the help text of a venue that isn't open yet.
    int getLockedVenueTextId(int course);
    // Descriptive name: the help text of a venue that is open.
    int getVenueHelpTextId(int course);
    // Descriptive name: flips one character cheat and clears the others.
    void toggleCharacterCheat(int index);
    // Descriptive name: which player is in a slot.
    char getSlotId(int index);
    // Descriptive name: spends a point on a stat, if there is one and the stat can go up.
    int raiseStat(int id, int stat);
    // Descriptive name: takes a point back from a stat, down to what it was.
    int lowerStat(int id, int stat);
    // Descriptive name: the stats of a player's rider with the board they chose.
    void getStats(int id, tRiderStat* stats);
    // Descriptive name: the player's stats with another board.
    void getStatsWithBoard(int id, int board, tRiderStat* stats);
    // Descriptive name: works out a player's four stats with a board.
    void fillStats(tPlayerSlot* slot, tBoardInfo* board, tRiderStat* stats);
    // Descriptive name: the number of the text for the player's rank.
    int getRankTextId(int id);
    // Descriptive name: the player's rank, from 0 for the highest to 9.
    int getRank(int id);
    // Descriptive name: the name of the player's rank.
    const unsigned short* getRankText(int id);
    // Descriptive name: the name of a rank, from 0 for the highest to 9.
    const unsigned short* getRankName(int rank);
    // Descriptive name: gives the sound the volumes and speaker mode of the options.
    void applyOptions();
    // Descriptive name: empties the trick books of all riders.
    void resetTrickBooks();
    // Descriptive name: keeps a rider's bests, and the course each was made on.
    void updateRiderRecords(int rider, tRiderResult results, int course);
    // Descriptive name: takes the roster of the replay file that was read.
    void useReplayRoster();
    // Descriptive name: empties all slots and gives the first one this pad.
    void setSinglePad(int pad);
    // Descriptive name: sets up a rider as the record has it, with the first outfit and board.
    void resetRecord(tRiderRecord* record, tRiderSetup* setup);
    // Descriptive name: gives a player's rider the starting values and record again.
    void resetRider(int id);
    // Descriptive name: gives a rider's record and progress their starting values.
    void resetProgress(int rider);
    // Descriptive name: makes the roster for the present mode.
    void setupEvent();
    // Descriptive name: fills the roster with the first player alone, with middling stats and the first board.
    void setupPractice();
    // Descriptive name: fills the roster with six riders in random order.
    void setupRandomRoster();
    // Descriptive name: fills the roster with as many riders of the computer as the options ask for.
    void setupComputers();
    // Descriptive name: gives each player's rider their points, their stats and what these can be raised to.
    void setupStatPoints();
    // Used by other classes; cGameData's own methods read Options directly.
    tGameOptions* getOptions() { return &Options; } // descriptive name
    tGameSettings* getSettings() { return &Options.Settings; } // descriptive name
    // Descriptive name: a copy of a rider's bests. By value, or createBestsPage of cFE3DStateRiderProfile doesn't match.
    tRiderBests getRiderBests(int id) const { return Options.RiderProgress[id].Bests; }

    // Descriptive name: keeps how each rider feels about the player at the end of a race.
    void keepRiderRelations() { keepRelations(&Circuit, Roster.Count, Roster.Entries); }

    /* 0x0004 */ int HasVideo;
    /* 0x0008 */ tGameOptions Options;
    /* 0x27DC */ tRaceRoster Roster;
    /* 0x30FC */ tPlayerSlot Slots[kNumPlayerSlots];
    /* 0x320C */ cWorldCircuit Circuit;
    // Descriptive name: Whether anything that is saved has changed since.
    /* 0x3258 */ int HasUnsavedChanges;
    // Descriptive name: The pad that controls a replay loaded from the memory card.
    /* 0x325C */ int ReplayPad;
    /* 0x3260 */ tNextScreen NextScreen;
    /* 0x3264 */ tRaceResults Results;
    /* 0x36FC */ void* ReplayFile;
    /* 0x3700 */ int ReplayFileSize;
    /* 0x3704 */ bool HasQuit;
    /* 0x3708 */ bool HasNextEvent;
    /* 0x370C */ bool HasNewRank;
    /* 0x3710 */ int IsReplayLoaded;
    /* 0x3714 */ char VideoPath[0x100];
    /* 0x3814 */ tVenue NextCourse; // a track
    /* 0x3818 */ tGameMode NextMode; // a mode, as Mode of the roster
    /* 0x381C */ int NextCount;
    /* 0x3820 */ int PointScale[kNumPlayerSlots];
    /* 0x3830 */ int AvailablePoints[kNumPlayerSlots];
    /* 0x3840 */ int MaxPoints[kNumPlayerSlots];
    /* 0x3850 */ int CurrentStats[kNumPlayerSlots][kNumStats];
    /* 0x3890 */ int MaxStats[kNumPlayerSlots][kNumStats];
    /* 0x38D0 */ int MinStats[kNumPlayerSlots][kNumStats];
};
// Descriptive name: The game's data: options, roster, player slots and records.
extern cGameData gGameData;

// Descriptive names: the three record lists of a course (tCourseRecords). An enum: the list below doesn't match with an int.
enum tRecordList {
    kRecordList_Race,
    kRecordList_Showoff,
    kRecordList_TimedRace
};

// Descriptive member names. A course record that a rider of the race has beaten (unnamed); the list ends with a
// negative rider. Size 0x10.
struct tHiScoreRecord {
    /* 0x0 */ int Rider;
    /* 0x4 */ tRecordList Kind; // the list it is in
    /* 0x8 */ tRecordTable* Part;
    /* 0xC */ tRecordEntry* Entry;
};
// Descriptive name: The records the riders of the race have beaten. In main/gamedatarecords.
extern tHiScoreRecord gBeatenRecords[5];

// Descriptive name: A course's fixed data: its name and its files.
class tVenueRecord {
public:
    /* 0x00 */ int Venue; // the id cModelNameList finds the model by
    /* 0x04 */ const char* Name; // the name the venue screen shows
    /* 0x08 */ const char* CapitalName;
    /* 0x0C */ int ShowoffTime; // descriptive name: the time a showoff starts with, in hundredths of a second
    /* 0x10 */ const char* ShortName; // a string read by setTitleString
    /* 0x14 */ const char* ModelFile; // the model's file name
    /* 0x18 */ int Unknown18;
};
// Descriptive name: One record per venue, indexed by tVenue.
extern tVenueRecord gVenueRecords[];

#endif /* MAIN_GAMEDATA_H */
